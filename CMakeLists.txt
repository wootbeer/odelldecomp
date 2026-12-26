cmake_minimum_required(VERSION 3.16)
project(Odell C CXX)

#   cmake -S . -B build
#   cmake --build build
#
# Builds the port. The byte match with the original is in decomp/ and has its own tools (docs/MATCHING.md).

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(ODELL_STATIC_SDL2 "Always build SDL2 from source and link it in (release builds)" OFF)

if(ANDROID)
	# Android 15 and later can have memory pages of 16 KB
	set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,-z,max-page-size=16384")
endif()

# SDL2: the installed one, or downloaded and built in if there is none
if(NOT ANDROID AND NOT ODELL_STATIC_SDL2)
	find_package(SDL2 CONFIG QUIET)
endif()
if(NOT TARGET SDL2::SDL2)
	message(STATUS "Fetching SDL2 release-2.32.10")
	include(FetchContent)
	if(ANDROID)
		# SDL's Java part loads libSDL2.so and libmain.so
		set(SDL_SHARED ON CACHE BOOL "" FORCE)
		set(SDL_STATIC OFF CACHE BOOL "" FORCE)
	else()
		set(SDL_SHARED OFF CACHE BOOL "" FORCE)
		set(SDL_STATIC ON CACHE BOOL "" FORCE)
	endif()
	set(SDL_TEST OFF CACHE BOOL "" FORCE)
	FetchContent_Declare(SDL2 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-2.32.10 GIT_SHALLOW TRUE)
	FetchContent_MakeAvailable(SDL2)
endif()

# The game, one file per object file of ODELL.EXE
set(GAME_SOURCES
	src/game/main.c src/game/window.c src/game/palette.c src/game/dib.c src/game/help.c
	src/game/rulers.c src/game/rulelist.c src/game/rulerdlg.c src/game/fishlist.c src/game/pickfish.c
	src/game/createfish.c src/game/guide.c src/game/newgame.c src/game/sound.c src/game/blit.c src/game/reef.c
	src/game/data.c src/game/info.c src/game/keys.c src/game/guidepage.c src/game/guidefish.c src/game/backdrop.c
	src/game/player.c src/game/tick.c src/game/anim.c src/game/stage.c src/game/draw.c src/game/status.c
	src/game/title.c src/game/about.c src/game/grid.c src/game/spritedraw.c src/game/globals.c
	src/game/reefview.c src/game/snapshot.c)

# Windows 3.1 on SDL2
set(SYS_SOURCES
	src/sys/w16.c src/sys/ne.c src/sys/sound.c src/sys/port_main.c src/sys/display.c src/sys/script.c src/sys/options.c src/sys/port.c
	src/sys/touch.c
	src/sys/w32_user.c src/sys/w32_dialog.c src/sys/w32_menu.c src/sys/w32_draw.c src/sys/w32_gdi.c
	src/sys/w32_filedlg.c src/sys/w32_kernel.c src/sys/smooth.c)

# OPL3 music: ymfm, ymfmidi and the DMXOPL bank (see licenses/)
file(GLOB OPL_SOURCES src/sys/vendor/ymfm/*.cpp src/sys/vendor/ymfmidi/*.cpp)
add_library(oplmusic STATIC src/sys/opl_music.cpp ${OPL_SOURCES})
target_include_directories(oplmusic PRIVATE src/sys/vendor/ymfm)

add_library(odell_game STATIC ${GAME_SOURCES})
target_include_directories(odell_game PRIVATE src/game src/sys)

if(ANDROID)
	add_library(odell SHARED ${SYS_SOURCES})
	set_target_properties(odell PROPERTIES OUTPUT_NAME main)
else()
	add_executable(odell WIN32 ${SYS_SOURCES})
	# not odell: to Windows that is the game's ODELL.EXE
	set_target_properties(odell PROPERTIES OUTPUT_NAME OdellDownUnder)
	if(WIN32)
		target_sources(odell PRIVATE res/odell.rc)
		target_include_directories(odell PRIVATE res)
		if(MSVC)
			target_link_options(odell PRIVATE /MANIFEST:NO)     # res/odell.manifest instead
		endif()
	endif()
endif()
target_include_directories(odell PRIVATE src/sys)
file(STRINGS VERSION PORT_VERSION LIMIT_COUNT 1)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS VERSION)
target_compile_definitions(odell PRIVATE PORT_VERSION="${PORT_VERSION}")
target_link_libraries(odell PRIVATE odell_game oplmusic)

if(MSVC)
	target_compile_options(oplmusic PRIVATE /W1)
	target_compile_options(odell_game PRIVATE /W3 /wd4244 /wd4245 /wd4305 /wd4018)
	target_compile_options(odell PRIVATE /W3 /wd4244 /wd4267)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
	# signed chars and wrapping ints, as on the original compiler
	target_compile_options(oplmusic PRIVATE -w)
	target_compile_options(odell_game PRIVATE -fsigned-char -fwrapv -fno-strict-aliasing -Wall -Wextra -Wno-unused
		-Wno-sign-compare -Wno-implicit-fallthrough -Wno-parentheses -Wno-empty-body)
	target_compile_options(odell PRIVATE -fsigned-char -fwrapv -fno-strict-aliasing -Wall -Wno-unused
		-Wno-format-truncation -Wno-stringop-truncation)
	if(NOT WIN32)
		target_link_libraries(odell PRIVATE m)
	endif()
endif()
if(MINGW)
	target_link_options(odell PRIVATE -static)
elseif(UNIX AND NOT APPLE AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
	target_link_options(odell PRIVATE -static-libgcc -static-libstdc++)
endif()

if(TARGET SDL2::SDL2main)
	target_link_libraries(odell PRIVATE SDL2::SDL2main)
endif()
if(TARGET SDL2::SDL2-static AND NOT ANDROID)
	target_link_libraries(odell PRIVATE SDL2::SDL2-static)
else()
	target_link_libraries(odell PRIVATE SDL2::SDL2)
endif()
