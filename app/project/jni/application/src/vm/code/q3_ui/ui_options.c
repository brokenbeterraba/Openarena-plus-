/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
/*
=======================================================================

SYSTEM CONFIGURATION MENU

=======================================================================
*/

#include "ui_local.h"


#define ART_FRAMEL			"menu/art_blueish/frame2_l"
#define ART_FRAMER			"menu/art_blueish/frame1_r"
#define ART_BACK0			"menu/art_blueish/back_0"
#define ART_BACK1			"menu/art_blueish/back_1"

#define ID_GRAPHICS			10
#define ID_DISPLAY			11
#define ID_SOUND			12
#define ID_NETWORK			13
#define ID_BACK				14
#define ID_CONTROLS			15
#define ID_GAMEPLAY			16
#define ID_PERFORMANCE		17
#define ID_PERF_BACK			120
#define ID_PERF_FPS			121
#define ID_PERF_FOV			122
#define ID_PERF_LOD			123

#define VERTICAL_SPACING	34

typedef struct {
	menuframework_s	menu;

	menutext_s		banner;
	menubitmap_s	framel;
	menubitmap_s	framer;

	menutext_s		graphics;
	menutext_s		display;
	menutext_s		sound;
	menutext_s		network;
	menutext_s		controls;
	menutext_s		gameplay;
	menutext_s		performance;
	menubitmap_s	back;
} optionsmenu_t;

static optionsmenu_t	s_options;

typedef struct {
	menuframework_s menu;
	menutext_s banner;
	menubitmap_s framel, framer, back;
	menulist_s fpscap, lod;
	menuslider_s fov;
} performanceMenu_t;

static performanceMenu_t s_performance;
static const char *performance_fps_names[] = {
	"20 FPS", "30 FPS", "40 FPS", "60 FPS", "120 FPS", "Unlimited", NULL
};
static const int performance_fps_values[] = { 20, 30, 40, 60, 120, 0 };
static const char *performance_lod_names[] = { "High", "Balanced", "Performance", NULL };

static void Performance_MenuEvent( void *ptr, int event ) {
	int id;
	if ( event != QM_ACTIVATED )
		return;
	id = ((menucommon_s *)ptr)->id;
	switch ( id ) {
	case ID_PERF_FPS:
		trap_Cvar_SetValue( "com_maxfps", performance_fps_values[s_performance.fpscap.curvalue] );
		break;
	case ID_PERF_FOV:
		trap_Cvar_SetValue( "cg_fov", s_performance.fov.curvalue );
		break;
	case ID_PERF_LOD:
		if ( s_performance.lod.curvalue == 0 ) {
			trap_Cvar_SetValue( "r_lodbias", 0 );
			trap_Cvar_SetValue( "r_subdivisions", 4 );
		} else if ( s_performance.lod.curvalue == 1 ) {
			trap_Cvar_SetValue( "r_lodbias", 1 );
			trap_Cvar_SetValue( "r_subdivisions", 12 );
		} else {
			trap_Cvar_SetValue( "r_lodbias", 1 );
			trap_Cvar_SetValue( "r_subdivisions", 20 );
		}
		break;
	case ID_PERF_BACK:
		UI_PopMenu();
		break;
	}
}

static void Performance_MenuInit( void ) {
	int i;
	int fps = (int)trap_Cvar_VariableValue( "com_maxfps" );
	int lodBias = (int)trap_Cvar_VariableValue( "r_lodbias" );
	int subdivisions = (int)trap_Cvar_VariableValue( "r_subdivisions" );

	memset( &s_performance, 0, sizeof(s_performance) );
	s_performance.menu.wrapAround = qtrue;
	s_performance.menu.fullscreen = qtrue;

	s_performance.banner.generic.type = MTYPE_BTEXT;
	s_performance.banner.generic.x = 320;
	s_performance.banner.generic.y = 16;
	s_performance.banner.string = "PERFORMANCE & VIEW";
	s_performance.banner.color = color_white;
	s_performance.banner.style = UI_CENTER;

	s_performance.framel.generic.type = MTYPE_BITMAP;
	s_performance.framel.generic.name = ART_FRAMEL;
	s_performance.framel.generic.flags = QMF_INACTIVE;
	s_performance.framel.generic.x = 8;
	s_performance.framel.generic.y = 76;
	s_performance.framel.width = 256;
	s_performance.framel.height = 334;

	s_performance.framer.generic.type = MTYPE_BITMAP;
	s_performance.framer.generic.name = ART_FRAMER;
	s_performance.framer.generic.flags = QMF_INACTIVE;
	s_performance.framer.generic.x = 376;
	s_performance.framer.generic.y = 76;
	s_performance.framer.width = 256;
	s_performance.framer.height = 334;

	s_performance.fpscap.generic.type = MTYPE_SPINCONTROL;
	s_performance.fpscap.generic.name = "Frame Rate Limit:";
	s_performance.fpscap.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_performance.fpscap.generic.x = 400;
	s_performance.fpscap.generic.y = 160;
	s_performance.fpscap.generic.callback = Performance_MenuEvent;
	s_performance.fpscap.generic.id = ID_PERF_FPS;
	s_performance.fpscap.itemnames = performance_fps_names;
	s_performance.fpscap.curvalue = 3;
	for ( i = 0; i < 6; i++ ) {
		if ( performance_fps_values[i] == fps ) {
			s_performance.fpscap.curvalue = i;
			break;
		}
	}

	s_performance.fov.generic.type = MTYPE_SLIDER;
	s_performance.fov.generic.name = "Field of View:";
	s_performance.fov.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_performance.fov.generic.x = 400;
	s_performance.fov.generic.y = 196;
	s_performance.fov.generic.callback = Performance_MenuEvent;
	s_performance.fov.generic.id = ID_PERF_FOV;
	s_performance.fov.minvalue = 70;
	s_performance.fov.maxvalue = 120;
	s_performance.fov.curvalue = Com_Clamp( 70, 120, trap_Cvar_VariableValue( "cg_fov" ) );

	s_performance.lod.generic.type = MTYPE_SPINCONTROL;
	s_performance.lod.generic.name = "World / Model LOD:";
	s_performance.lod.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_performance.lod.generic.x = 400;
	s_performance.lod.generic.y = 232;
	s_performance.lod.generic.callback = Performance_MenuEvent;
	s_performance.lod.generic.id = ID_PERF_LOD;
	s_performance.lod.itemnames = performance_lod_names;
	s_performance.lod.curvalue = (lodBias <= 0) ? 0 : ((subdivisions >= 20) ? 2 : 1);

	s_performance.back.generic.type = MTYPE_BITMAP;
	s_performance.back.generic.name = ART_BACK0;
	s_performance.back.generic.flags = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_performance.back.generic.callback = Performance_MenuEvent;
	s_performance.back.generic.id = ID_PERF_BACK;
	s_performance.back.generic.x = 0;
	s_performance.back.generic.y = 480 - 64;
	s_performance.back.width = 128;
	s_performance.back.height = 64;
	s_performance.back.focuspic = ART_BACK1;

	Menu_AddItem( &s_performance.menu, &s_performance.banner );
	Menu_AddItem( &s_performance.menu, &s_performance.framel );
	Menu_AddItem( &s_performance.menu, &s_performance.framer );
	Menu_AddItem( &s_performance.menu, &s_performance.fpscap );
	Menu_AddItem( &s_performance.menu, &s_performance.fov );
	Menu_AddItem( &s_performance.menu, &s_performance.lod );
	Menu_AddItem( &s_performance.menu, &s_performance.back );
}

static void Performance_Menu( void ) {
	Performance_MenuInit();
	UI_PushMenu( &s_performance.menu );
	Menu_SetCursorToItem( &s_performance.menu, &s_performance.fpscap );
}



/*
=================
Options_Event
=================
*/
static void Options_Event( void* ptr, int event ) {
	if( event != QM_ACTIVATED ) {
		return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
	case ID_GRAPHICS:
		UI_GraphicsOptionsMenu();
		break;

	case ID_DISPLAY:
		UI_DisplayOptionsMenu();
		break;

	case ID_SOUND:
		UI_SoundOptionsMenu();
		break;

	case ID_NETWORK:
		UI_NetworkOptionsMenu();
		break;

	case ID_CONTROLS:
		UI_ControlsMenu();
		break;

	case ID_GAMEPLAY:
		UI_PreferencesMenu();
		break;

	case ID_PERFORMANCE:
		Performance_Menu();
		break;

	case ID_BACK:
		UI_PopMenu();
		break;
	}
}


/*
===============
SystemConfig_Cache
===============
*/
void SystemConfig_Cache( void ) {
	trap_R_RegisterShaderNoMip( ART_FRAMEL );
	trap_R_RegisterShaderNoMip( ART_FRAMER );
	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
}

/*
===============
Options_MenuInit
===============
*/
void Options_MenuInit( void ) {
	int				y;
	uiClientState_t	cstate;

	memset( &s_options, 0, sizeof(optionsmenu_t) );

	SystemConfig_Cache();
	s_options.menu.wrapAround = qtrue;

	trap_GetClientState( &cstate );
	if ( cstate.connState >= CA_CONNECTED ) {
		s_options.menu.fullscreen = qfalse;
	}
	else {
		s_options.menu.fullscreen = qtrue;
	}

	s_options.banner.generic.type	= MTYPE_BTEXT;
	s_options.banner.generic.flags	= QMF_CENTER_JUSTIFY;
	s_options.banner.generic.x		= 320;
	s_options.banner.generic.y		= 16;
	s_options.banner.string		    = "SYSTEM SETUP";
	s_options.banner.color			= color_white;
	s_options.banner.style			= UI_CENTER;

	s_options.framel.generic.type  = MTYPE_BITMAP;
	s_options.framel.generic.name  = ART_FRAMEL;
	s_options.framel.generic.flags = QMF_INACTIVE;
	s_options.framel.generic.x	   = 8;  
	s_options.framel.generic.y	   = 76;
	s_options.framel.width  	   = 256;
	s_options.framel.height  	   = 334;

	s_options.framer.generic.type  = MTYPE_BITMAP;
	s_options.framer.generic.name  = ART_FRAMER;
	s_options.framer.generic.flags = QMF_INACTIVE;
	s_options.framer.generic.x	   = 376;
	s_options.framer.generic.y	   = 76;
	s_options.framer.width  	   = 256;
	s_options.framer.height  	   = 334;

	y = 132;
	s_options.graphics.generic.type		= MTYPE_PTEXT;
	s_options.graphics.generic.flags	= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.graphics.generic.callback	= Options_Event;
	s_options.graphics.generic.id		= ID_GRAPHICS;
	s_options.graphics.generic.x		= 320;
	s_options.graphics.generic.y		= y;
	s_options.graphics.string			= "GRAPHICS";
	s_options.graphics.color			= color_red;
	s_options.graphics.style			= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.display.generic.type		= MTYPE_PTEXT;
	s_options.display.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.display.generic.callback	= Options_Event;
	s_options.display.generic.id		= ID_DISPLAY;
	s_options.display.generic.x			= 320;
	s_options.display.generic.y			= y;
	s_options.display.string			= "DISPLAY";
	s_options.display.color				= color_red;
	s_options.display.style				= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.controls.generic.type		= MTYPE_PTEXT;
	s_options.controls.generic.flags	= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.controls.generic.callback	= Options_Event;
	s_options.controls.generic.id		= ID_CONTROLS;
	s_options.controls.generic.x		= 320;
	s_options.controls.generic.y		= y;
	s_options.controls.string			= "CONTROLS";
	s_options.controls.color			= color_red;
	s_options.controls.style			= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.gameplay.generic.type		= MTYPE_PTEXT;
	s_options.gameplay.generic.flags	= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.gameplay.generic.callback	= Options_Event;
	s_options.gameplay.generic.id		= ID_GAMEPLAY;
	s_options.gameplay.generic.x		= 320;
	s_options.gameplay.generic.y		= y;
	s_options.gameplay.string			= "GAMEPLAY & HUD";
	s_options.gameplay.color			= color_red;
	s_options.gameplay.style			= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.performance.generic.type		= MTYPE_PTEXT;
	s_options.performance.generic.flags	= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.performance.generic.callback	= Options_Event;
	s_options.performance.generic.id		= ID_PERFORMANCE;
	s_options.performance.generic.x		= 320;
	s_options.performance.generic.y		= y;
	s_options.performance.string			= "PERFORMANCE & VIEW";
	s_options.performance.color			= color_red;
	s_options.performance.style			= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.sound.generic.type		= MTYPE_PTEXT;
	s_options.sound.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.sound.generic.callback	= Options_Event;
	s_options.sound.generic.id			= ID_SOUND;
	s_options.sound.generic.x			= 320;
	s_options.sound.generic.y			= y;
	s_options.sound.string				= "SOUND";
	s_options.sound.color				= color_red;
	s_options.sound.style				= UI_CENTER;

	y += VERTICAL_SPACING;
	s_options.network.generic.type		= MTYPE_PTEXT;
	s_options.network.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.network.generic.callback	= Options_Event;
	s_options.network.generic.id		= ID_NETWORK;
	s_options.network.generic.x			= 320;
	s_options.network.generic.y			= y;
	s_options.network.string			= "NETWORK";
	s_options.network.color				= color_red;
	s_options.network.style				= UI_CENTER;

	s_options.back.generic.type	    = MTYPE_BITMAP;
	s_options.back.generic.name     = ART_BACK0;
	s_options.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_options.back.generic.callback = Options_Event;
	s_options.back.generic.id	    = ID_BACK;
	s_options.back.generic.x		= 0;
	s_options.back.generic.y		= 480-64;
	s_options.back.width  		    = 128;
	s_options.back.height  		    = 64;
	s_options.back.focuspic         = ART_BACK1;

	Menu_AddItem( &s_options.menu, ( void * ) &s_options.banner );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.framel );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.framer );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.graphics );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.display );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.sound );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.network );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.controls );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.gameplay );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.performance );
	Menu_AddItem( &s_options.menu, ( void * ) &s_options.back );
}


/*
===============
UI_SystemConfigMenu
===============
*/
void UI_SystemConfigMenu( void ) {
	Options_MenuInit();
	UI_PushMenu ( &s_options.menu );
}
