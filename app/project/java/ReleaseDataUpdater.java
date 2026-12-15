/*
 * OpenArena Plus release-data updater.
 *
 * Checks the latest GitHub Release on every application startup. It downloads
 * only when the installed data tag differs, verifies the archive SHA-256 and
 * every file listed in MANIFEST.sha256, then swaps baseoa atomically.
 */
package net.sourceforge.clonekeenplus;

import android.util.Log;
import java.io.BufferedInputStream;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.security.MessageDigest;
import java.util.Locale;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import org.json.JSONArray;
import org.json.JSONObject;

final class ReleaseDataUpdater
{
    private static final String TAG = "OpenArenaData";
    private static final String RELEASES_API =
        "https://api.github.com/repos/brokenbeterraba/Openarena-plus-/releases/latest";
    private static final long MAX_ARCHIVE_BYTES = 1024L * 1024L * 1024L;
    private static final long MAX_UNPACKED_BYTES = 2L * 1024L * 1024L * 1024L;

    interface Callback
    {
        void onComplete(boolean usableData, boolean updated, String message);
    }

    private ReleaseDataUpdater() {}

    static void checkLatest(final MainActivity activity, final Callback callback)
    {
        Thread worker = new Thread(new Runnable()
        {
            @Override
            public void run()
            {
                boolean usable = false;
                boolean updated = false;
                String message = "Using installed game data";
                try
                {
                    File dataDir = new File(Globals.DataDir);
                    if (!dataDir.isAbsolute())
                        throw new Exception("Invalid game-data directory");
                    if (!dataDir.exists() && !dataDir.mkdirs())
                        throw new Exception("Cannot create game-data directory");

                    File baseoa = new File(dataDir, "baseoa");
                    File interruptedBackup = new File(dataDir, ".openarena-baseoa-backup");
                    if (!baseoa.exists() && interruptedBackup.isDirectory())
                    {
                        if (!interruptedBackup.renameTo(baseoa))
                            throw new Exception("Cannot recover previous game data after interrupted update");
                    }
                    else if (baseoa.isDirectory() && interruptedBackup.exists())
                    {
                        deleteRecursively(interruptedBackup);
                    }
                    String installedVersion = readSmallFile(new File(dataDir, ".openarena-data-version"));
                    ReleaseInfo release = fetchLatestRelease();

                    if (release.tag.equals(installedVersion) && isUsableBaseoa(baseoa))
                    {
                        usable = true;
                        message = "Game data is up to date (" + release.tag + ")";
                    }
                    else
                    {
                        installRelease(dataDir, baseoa, release);
                        usable = isUsableBaseoa(baseoa);
                        updated = usable;
                        message = usable ? "Game data updated to " + release.tag : "Game data validation failed";
                    }
                }
                catch (Exception e)
                {
                    Log.e(TAG, "Release update failed", e);
                    File localBaseoa = new File(Globals.DataDir, "baseoa");
                    usable = isUsableBaseoa(localBaseoa);
                    message = usable
                        ? "Update unavailable; using verified local game data"
                        : "Cannot download current game data. Check your connection and try again.";
                }

                final boolean resultUsable = usable;
                final boolean resultUpdated = updated;
                final String resultMessage = message;
                activity.runOnUiThread(new Runnable()
                {
                    @Override
                    public void run()
                    {
                        if (callback != null)
                            callback.onComplete(resultUsable, resultUpdated, resultMessage);
                    }
                });
            }
        }, "OpenArena-ReleaseData");
        worker.setDaemon(true);
        worker.start();
    }

    private static final class ReleaseInfo
    {
        final String tag;
        final String archiveUrl;
        final String checksumUrl;

        ReleaseInfo(String releaseTag, String dataUrl, String hashUrl)
        {
            tag = releaseTag;
            archiveUrl = dataUrl;
            checksumUrl = hashUrl;
        }
    }

    private static ReleaseInfo fetchLatestRelease() throws Exception
    {
        HttpURLConnection connection = openConnection(RELEASES_API);
        try
        {
            JSONObject release = new JSONObject(readText(connection.getInputStream(), 1024 * 1024));
            if (release.optBoolean("draft", true) || release.optBoolean("prerelease", true))
                throw new Exception("Latest release is not a stable published release");

            String tag = release.getString("tag_name");
            JSONArray assets = release.getJSONArray("assets");
            String archive = null;
            String checksum = null;
            for (int i = 0; i < assets.length(); i++)
            {
                JSONObject asset = assets.getJSONObject(i);
                String name = asset.optString("name", "");
                String url = asset.optString("browser_download_url", "");
                if ("openarena-data.zip".equals(name))
                    archive = url;
                else if ("openarena-data.zip.sha256".equals(name))
                    checksum = url;
            }
            if (tag.length() == 0 || archive == null || checksum == null)
                throw new Exception("Latest release does not contain the data archive and SHA-256");
            return new ReleaseInfo(tag, archive, checksum);
        }
        finally
        {
            connection.disconnect();
        }
    }

    private static void installRelease(File dataDir, File targetBaseoa, ReleaseInfo release) throws Exception
    {
        File archive = new File(dataDir, ".openarena-data.download");
        File checksumFile = new File(dataDir, ".openarena-data.sha256");
        File staging = new File(dataDir, ".openarena-data-staging");
        File stagedBaseoa = new File(staging, "baseoa");
        File backup = new File(dataDir, ".openarena-baseoa-backup");

        deleteRecursively(staging);
        if (archive.exists() && !archive.delete())
            throw new Exception("Cannot clear previous data download");
        if (checksumFile.exists() && !checksumFile.delete())
            throw new Exception("Cannot clear previous checksum");

        download(release.checksumUrl, checksumFile, 4096);
        String expectedHash = readSmallFile(checksumFile).trim().split("\\s+")[0].toLowerCase(Locale.US);
        if (expectedHash.length() != 64)
            throw new Exception("Invalid SHA-256 file");

        download(release.archiveUrl, archive, MAX_ARCHIVE_BYTES);
        String actualHash = sha256(archive);
        if (!expectedHash.equals(actualHash))
            throw new Exception("Game-data archive SHA-256 mismatch");

        if (!staging.mkdirs())
            throw new Exception("Cannot create staging directory");
        extractSafely(archive, staging);
        verifyManifest(new File(staging, "MANIFEST.sha256"), stagedBaseoa);

        // Keep Android-specific logic and user-installed PK3 add-ons that are
        // not part of the audited core-data manifest. Files included in the new
        // manifest are deliberately replaced with the verified updated versions.
        preserveLocalPk3Files(targetBaseoa, stagedBaseoa);

        deleteRecursively(backup);
        boolean hadOldData = targetBaseoa.exists();
        if (hadOldData && !targetBaseoa.renameTo(backup))
            throw new Exception("Cannot move previous game data to backup");

        if (!stagedBaseoa.renameTo(targetBaseoa))
        {
            if (hadOldData)
                backup.renameTo(targetBaseoa);
            throw new Exception("Cannot activate downloaded game data");
        }

        File versionTemp = new File(dataDir, ".openarena-data-version.tmp");
        writeText(versionTemp, release.tag + "\n");
        File version = new File(dataDir, ".openarena-data-version");
        if (version.exists() && !version.delete())
        {
            deleteRecursively(targetBaseoa);
            if (hadOldData)
                backup.renameTo(targetBaseoa);
            throw new Exception("Cannot replace game-data version marker");
        }
        if (!versionTemp.renameTo(version))
        {
            deleteRecursively(targetBaseoa);
            if (hadOldData)
                backup.renameTo(targetBaseoa);
            throw new Exception("Cannot commit game-data version marker");
        }

        deleteRecursively(backup);
        deleteRecursively(staging);
        archive.delete();
        checksumFile.delete();
    }

    private static HttpURLConnection openConnection(String address) throws Exception
    {
        HttpURLConnection connection = (HttpURLConnection)new URL(address).openConnection();
        connection.setConnectTimeout(20000);
        connection.setReadTimeout(45000);
        connection.setInstanceFollowRedirects(true);
        connection.setRequestProperty("User-Agent", "OpenArena-Plus-Android");
        connection.setRequestProperty("Accept", "application/vnd.github+json, application/octet-stream, text/plain");
        connection.setRequestProperty("Cache-Control", "no-cache");
        int status = connection.getResponseCode();
        if (status < 200 || status >= 300)
        {
            connection.disconnect();
            throw new Exception("HTTP " + status + " while fetching release data");
        }
        return connection;
    }

    private static void download(String address, File output, long maxBytes) throws Exception
    {
        HttpURLConnection connection = openConnection(address);
        InputStream input = null;
        OutputStream out = null;
        try
        {
            long length = connection.getContentLengthLong();
            if (length > maxBytes)
                throw new Exception("Download exceeds allowed size");
            input = new BufferedInputStream(connection.getInputStream());
            out = new FileOutputStream(output);
            byte[] buffer = new byte[32768];
            long total = 0;
            int count;
            while ((count = input.read(buffer)) != -1)
            {
                total += count;
                if (total > maxBytes)
                    throw new Exception("Download exceeds allowed size");
                out.write(buffer, 0, count);
            }
            out.flush();
            if (total == 0 || (length >= 0 && total != length))
                throw new Exception("Incomplete download");
        }
        finally
        {
            if (input != null) try { input.close(); } catch (Exception ignored) {}
            if (out != null) try { out.close(); } catch (Exception ignored) {}
            connection.disconnect();
        }
    }

    private static void extractSafely(File archive, File staging) throws Exception
    {
        ZipInputStream zip = new ZipInputStream(new BufferedInputStream(new FileInputStream(archive)));
        byte[] buffer = new byte[32768];
        long total = 0;
        try
        {
            ZipEntry entry;
            while ((entry = zip.getNextEntry()) != null)
            {
                String name = entry.getName().replace('\\', '/');
                if (name.startsWith("/") || name.indexOf("../") >= 0 || name.equals("..") || name.startsWith("../"))
                    throw new Exception("Unsafe path inside game-data archive");
                File destination = new File(staging, name);
                String root = staging.getCanonicalPath() + File.separator;
                if (!destination.getCanonicalPath().startsWith(root))
                    throw new Exception("Archive entry escapes staging directory");

                if (entry.isDirectory())
                {
                    if (!destination.isDirectory() && !destination.mkdirs())
                        throw new Exception("Cannot create directory from archive");
                }
                else
                {
                    File parent = destination.getParentFile();
                    if (parent != null && !parent.exists() && !parent.mkdirs())
                        throw new Exception("Cannot create archive directory");
                    FileOutputStream out = new FileOutputStream(destination);
                    try
                    {
                        int count;
                        while ((count = zip.read(buffer)) != -1)
                        {
                            total += count;
                            if (total > MAX_UNPACKED_BYTES)
                                throw new Exception("Unpacked game data exceeds allowed size");
                            out.write(buffer, 0, count);
                        }
                        out.flush();
                    }
                    finally
                    {
                        out.close();
                    }
                }
                zip.closeEntry();
            }
        }
        finally
        {
            zip.close();
        }
    }

    private static void verifyManifest(File manifest, File baseoa) throws Exception
    {
        if (!manifest.isFile() || !baseoa.isDirectory())
            throw new Exception("Game-data archive has an invalid structure");
        BufferedReader reader = new BufferedReader(new InputStreamReader(new FileInputStream(manifest), "UTF-8"));
        int verified = 0;
        try
        {
            String line;
            while ((line = reader.readLine()) != null)
            {
                line = line.trim();
                if (line.length() == 0 || line.startsWith("#"))
                    continue;
                String[] parts = line.split("\\s+", 2);
                if (parts.length != 2 || parts[0].length() != 64)
                    throw new Exception("Malformed game-data manifest");
                String relative = parts[1].trim();
                if (relative.startsWith("*"))
                    relative = relative.substring(1);
                if (relative.length() == 0 || relative.startsWith("/") || relative.contains(".."))
                    throw new Exception("Unsafe path in game-data manifest");
                File file = new File(baseoa, relative);
                if (!file.getCanonicalPath().startsWith(baseoa.getCanonicalPath() + File.separator) || !file.isFile())
                    throw new Exception("Missing file listed in game-data manifest: " + relative);
                if (!parts[0].equalsIgnoreCase(sha256(file)))
                    throw new Exception("Game-data file checksum mismatch: " + relative);
                verified++;
            }
        }
        finally
        {
            reader.close();
        }
        if (verified == 0 || !new File(baseoa, "pak0.pk3").isFile())
            throw new Exception("Game-data manifest did not validate required OpenArena data");
    }

    private static boolean isUsableBaseoa(File baseoa)
    {
        return new File(baseoa, "pak0.pk3").isFile() && new File(baseoa, "pak0.pk3").length() > 1024L * 1024L;
    }

    private static String sha256(File file) throws Exception
    {
        MessageDigest digest = MessageDigest.getInstance("SHA-256");
        InputStream input = new BufferedInputStream(new FileInputStream(file));
        try
        {
            byte[] buffer = new byte[32768];
            int count;
            while ((count = input.read(buffer)) != -1)
                digest.update(buffer, 0, count);
        }
        finally
        {
            input.close();
        }
        byte[] hash = digest.digest();
        StringBuilder result = new StringBuilder(64);
        for (int i = 0; i < hash.length; i++)
            result.append(String.format(Locale.US, "%02x", hash[i] & 0xff));
        return result.toString();
    }

    private static String readSmallFile(File file) throws Exception
    {
        if (!file.isFile() || file.length() > 1024 * 1024)
            return "";
        BufferedReader reader = new BufferedReader(new InputStreamReader(new FileInputStream(file), "UTF-8"));
        try
        {
            StringBuilder result = new StringBuilder();
            String line;
            while ((line = reader.readLine()) != null)
            {
                if (result.length() > 0)
                    result.append('\n');
                result.append(line);
            }
            return result.toString();
        }
        finally
        {
            reader.close();
        }
    }

    private static void writeText(File file, String value) throws Exception
    {
        FileOutputStream out = new FileOutputStream(file);
        try
        {
            out.write(value.getBytes("UTF-8"));
            out.flush();
        }
        finally
        {
            out.close();
        }
    }

    private static void preserveLocalPk3Files(File oldBaseoa, File newBaseoa) throws Exception
    {
        if (oldBaseoa == null || !oldBaseoa.isDirectory())
            return;
        File[] oldFiles = oldBaseoa.listFiles();
        if (oldFiles == null)
            return;
        for (int i = 0; i < oldFiles.length; i++)
        {
            File oldFile = oldFiles[i];
            String name = oldFile.getName();
            if (!oldFile.isFile() || !name.toLowerCase(Locale.US).endsWith(".pk3"))
                continue;
            File newFile = new File(newBaseoa, name);
            if (!newFile.exists())
                copyFile(oldFile, newFile);
        }
    }

    private static void copyFile(File source, File destination) throws Exception
    {
        FileInputStream in = new FileInputStream(source);
        FileOutputStream out = new FileOutputStream(destination);
        try
        {
            byte[] buffer = new byte[16384];
            int count;
            while ((count = in.read(buffer)) != -1)
                out.write(buffer, 0, count);
            out.flush();
        }
        finally
        {
            in.close();
            out.close();
        }
    }

    private static void deleteRecursively(File file)
    {
        if (file == null || !file.exists())
            return;
        if (file.isDirectory())
        {
            File[] children = file.listFiles();
            if (children != null)
                for (int i = 0; i < children.length; i++)
                    deleteRecursively(children[i]);
        }
        file.delete();
    }
}
