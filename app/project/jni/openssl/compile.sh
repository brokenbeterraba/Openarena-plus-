#!/bin/sh

if [ -z "$ARCH_LIST" ] || [ "$ARCH_LIST" = "all" ]; then
	ARCH_LIST="arm64-v8a armeabi-v7a x86_64 x86"
fi

PARALLEL=false

mkdir -p build

build() {
	ARCH=$1
	NO_ASM=""

	case $ARCH in
		armeabi-v7a)
			#NO_ASM="-DOPENSSL_NO_ASM=1" # Assembler in OpenSSL is broken when using clang
			export CONFIGURE_ARCH=android-arm
			;;
		x86)
			export CONFIGURE_ARCH=android-x86
			;;
		arm64-v8a)
			export CONFIGURE_ARCH=android-arm64
			;;
		x86_64)
			#NO_ASM="-DOPENSSL_NO_ASM=1" # Assembler in OpenSSL is broken when using clang
			export CONFIGURE_ARCH=android64-x86_64 # No-asm variant
			;;
		*)
			echo "Arch $ARCH not defined"
			exit 1;;
	esac

	rm -rf build/$ARCH
	mkdir -p build/$ARCH
	cd build/$ARCH

	tar -x -v -z -f ../../openssl-1.1.1j.tar.gz --strip=1
	# OpenSSL 1.1.1j predates NDK r22+ support. Backport the Android target
	# configuration from 1.1.1l while keeping the project's pinned 1.1.1j code.
	cp ../../ndk-r22-15-android.conf Configurations/15-android.conf || exit 1

	env LDFLAGS="-shared -landroid -llog" \
		CFLAGS="$NO_ASM" \
		CPPFLAGS="-D__ANDROID_API__=24" \
		../../setCrossEnvironment-$ARCH.sh \
		sh -c '
		CC_BASENAME=$(basename "$CC")
		CC_PREFIX=${CC_BASENAME%-clang}
		ln -sf "$AR" "$CC_PREFIX-ar"
		export PATH="$(pwd):$(dirname "$CC"):$PATH"
		if [ -z "$ANDROID_NDK_HOME" ] || [ ! -d "$ANDROID_NDK_HOME/toolchains/llvm" ]; then
			ANDROID_NDK_HOME="$(cd "$(dirname "$CC")/../../../../.." && pwd)"
			export ANDROID_NDK_HOME
		fi
		export CC=clang
		export AR=ar
		./Configure shared no-zlib --prefix="$(pwd)/dist" --openssldir=. $CONFIGURE_ARCH -fPIC' \
		|| exit 1

	sed -i.old 's/^CNF_CPPFLAGS=.*/CNF_CPPFLAGS=/' Makefile
	sed -i.old 's/^CNF_CFLAGS=.*/CNF_CFLAGS=/' Makefile
	sed -i.old 's/^CNF_CXXFLAGS=.*/CNF_CXXFLAGS=/' Makefile
	sed -i.old 's/^CNF_LDFLAGS=.*/CNF_LDFLAGS=/' Makefile
	sed -i.old 's/^SHLIB_VERSION_NUMBER=.*/SHLIB_VERSION_NUMBER=sdl.1.so/' Makefile
	if [ "$ARCH" = armeabi-v7a ]; then
		sed -i.old 's/-DPOLY1305_ASM //' Makefile
		sed -i.old 's@crypto/poly1305/poly1305-armv4.S @@' Makefile
		sed -i.old 's@crypto/poly1305/poly1305-armv4.o @@' Makefile
	fi

	env LDFLAGS="-shared -landroid -llog" \
		CFLAGS="$NO_ASM" \
		../../setCrossEnvironment-$ARCH.sh \
		sh -c '
		export PATH="$(pwd):$(dirname "$CC"):$PATH"
		make -j8' \
		|| exit 1

	cd ../..

	rm -rf lib/$ARCH
	mkdir -p lib/$ARCH
	cp build/$ARCH/libcrypto.so.sdl.1.so lib/${ARCH}/libcrypto.so.sdl.1.so || exit 1
	cp build/$ARCH/libssl.so.sdl.1.so lib/${ARCH}/libssl.so.sdl.1.so || exit 1
}


if $PARALLEL; then
	PIDS=""
	for ARCH in $ARCH_LIST; do
		build $ARCH &
		PIDS="$PIDS $!"
	done

	for PID in $PIDS; do
		wait $PID || exit 1
	done
else
	for ARCH in $ARCH_LIST; do
		build $ARCH || exit 1
	done
fi

FIRSTARCH=`echo $ARCH_LIST | sed 's/ .*//'`
rm -rf include
echo "cp -r -L build/$FIRSTARCH/include ./"
cp -r -L build/$FIRSTARCH/include ./ || exit 1
patch -p1 < opensslconf.h.patch || exit 1

rm -rf build
