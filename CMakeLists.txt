# Required - cmake complains about 3.1 being deprecated, so bump to 3.10
cmake_minimum_required(VERSION 3.10)
# Yay! :D
set(PROJECT_NAME "dvd_info")
set(PROJECT_VERSION "3.0")
set(CPACK_PACKAGE_VERSION "3.0")

# Display what compiler is doing
set(CMAKE_VERBOSE_MAKEFILE ON CACHE BOOL "ON")

# Don't check for c++ compiler
project(dvd_info LANGUAGES C)

# Look for include files and libraries outside of baseline /usr, but respecting install prefix first
# This is needed on FreeBSD where non-system packages are in /usr/local
include_directories(AFTER "${CMAKE_INSTALL_PREFIX}/include")
link_directories(AFTER "${CMAKE_INSTALL_PREFIX}/lib")

# Get fancy variables
include(GNUInstallDirs)

# Use pkg-config
find_package(PkgConfig REQUIRED)
# libdvdread 6.1.0 changed how files are accessed
pkg_check_modules(DVDREAD REQUIRED dvdread>=6.1.0)
pkg_check_modules(DVDCSS REQUIRED IMPORTED_TARGET libdvdcss)
# libmpv doesn't have a specific version needed
pkg_check_modules(MPV mpv)

# Build dvd_info, requires math library as well (-lm)
add_executable(dvd_info dvd_info.c dvd_open.c dvd_drive.c dvd_vmg_ifo.c dvd_track.c dvd_cell.c dvd_vts.c dvd_udf.c dvd_video.c dvd_audio.c dvd_subtitles.c dvd_time.c dvd_json.c dvd_chapter.c dvd_xchap.c dvd_init.c dvd_files.c)
target_link_libraries(dvd_info PRIVATE dvdread)
target_link_libraries(dvd_info PRIVATE dvdcss)
target_link_libraries(dvd_info PRIVATE m)
if(MINGW)
	target_link_options(dvd_info PRIVATE -static)
endif()
INSTALL(FILES dvd_info PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
INSTALL(FILES dvd_info.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

# Build dvd_copy
add_executable(dvd_copy dvd_copy.c dvd_drive.c dvd_open.c dvd_vmg_ifo.c dvd_track.c dvd_cell.c dvd_vts.c dvd_udf.c dvd_vob.c dvd_audio.c dvd_subtitles.c dvd_time.c dvd_chapter.c)
target_link_libraries(dvd_copy PRIVATE dvdread)
target_link_libraries(dvd_copy PRIVATE dvdcss)
target_link_libraries(dvd_copy PRIVATE m)
if(MINGW)
	target_link_options(dvd_copy PRIVATE -static)
endif()
INSTALL(FILES dvd_copy PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
INSTALL(FILES dvd_copy.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

# Build dvd_backup
add_executable(dvd_backup dvd_backup.c dvd_drive.c dvd_open.c dvd_vmg_ifo.c dvd_vts.c dvd_udf.c dvd_vob.c)
target_link_libraries(dvd_backup PRIVATE dvdread)
target_link_libraries(dvd_backup PRIVATE dvdcss)
target_link_libraries(dvd_backup PRIVATE m)
if(MINGW)
	target_link_options(dvd_backup PRIVATE -static)
endif()
INSTALL(FILES dvd_backup PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
INSTALL(FILES dvd_backup.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

# Build dvd_debug
add_executable(dvd_debug dvd_debug.c)
target_link_libraries(dvd_debug PRIVATE dvdread)
target_link_libraries(dvd_debug PRIVATE dvdcss)
if(MINGW)
	target_link_options(dvd_debug PRIVATE -static)
endif()
INSTALL(FILES dvd_debug PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
# dvd_debug doesn't have a man page
# INSTALL(FILES dvd_debug.1 DESTINATION man/man1)

# dvd_rip is a shell script, so just copy it over
INSTALL(FILES dvd_rip PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
INSTALL(FILES dvd_rip.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

# Build dvd_drive_status for Linux
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	add_executable(dvd_drive_status dvd_drive_status.c)
	INSTALL(FILES dvd_drive_status PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	INSTALL(FILES dvd_drive_status.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
endif()

# Copy dvd_eject script for Linux
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	INSTALL(FILES dvd_eject PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	# INSTALL(FILES dvd_eject.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
endif()

# Build dvd_drive_status for FreeBSD
if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
	add_executable(dvd_drive_status freebsd/dvd_drive_status.c)
	target_link_libraries(dvd_drive_status PRIVATE dvdread)
	target_link_libraries(dvd_drive_status PRIVATE dvdcss)
	INSTALL(FILES dvd_drive_status PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	# INSTALL(FILES freebsd/dvd_drive_status.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
endif()

# Copy dvd_eject script for FreeBSD
if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
	INSTALL(FILES freebsd/dvd_eject PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	INSTALL(FILES freebsd/dvd_eject.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
endif()

# Documentation
INSTALL(FILES README.md LICENSE PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ DESTINATION share/doc/${PROJECT_NAME})

# If libmpv was found by pkgconfig, then build dvd_player
if(MPV_FOUND)
	add_executable(dvd_player dvd_player.c dvd_drive.c dvd_open.c dvd_vmg_ifo.c dvd_track.c dvd_cell.c dvd_vts.c dvd_udf.c dvd_audio.c dvd_subtitles.c dvd_time.c dvd_chapter.c dvd_video.c)
	target_link_libraries(dvd_player PRIVATE dvdread)
	target_link_libraries(dvd_player PRIVATE dvdcss)
	target_link_libraries(dvd_player PRIVATE m)
	target_link_libraries(dvd_player PRIVATE mpv)
	if(MINGW)
		target_link_options(dvd_debug PRIVATE -static)
	endif()
	INSTALL(FILES dvd_player PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	INSTALL(FILES dvd_player.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

	# Old DVD ripping program, replaced by dvd_rip
	# add_executable(dvd_trip dvd_trip.c dvd_drive.c dvd_open.c dvd_vmg_ifo.c dvd_track.c dvd_cell.c dvd_vts.c dvd_udf.c dvd_audio.c dvd_subtitles.c dvd_time.c dvd_chapter.c dvd_video.c)
	# target_link_libraries(dvd_trip PRIVATE dvdread)
	# target_link_libraries(dvd_trip PRIVATE m)
	# target_link_libraries(dvd_trip PRIVATE mpv)
	# INSTALL(FILES dvd_trip PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE DESTINATION bin)
	# INSTALL(FILES dvd_trip.1 DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
endif()

target_include_directories(dvd_info PRIVATE "/usr/pkg/include")
get_property(includeDirs TARGET dvd_info PROPERTY INCLUDE_DIRECTORIES)
message("Include directories: ${includeDirs}")

# cmake doesn't have a native uninstall option
add_custom_target("uninstall")
add_custom_command(
	TARGET "uninstall"
	POST_BUILD
	COMMAND xargs < install_manifest.txt rm -v
	COMMAND rmdir -v ${CMAKE_INSTALL_PREFIX}/share/doc/${PROJECT_NAME}
)

set(CPACK_PACKAGE_CONTACT "Steve Dibb <steve.dibb@gmail.com>")
set(CPACK_PACKAGE_DESCRIPTION "DVD command-line utilities")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "DVD command-line utilities")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/beandog/dvd_info")

set(CPACK_DEBIAN_PACKAGE_NAME "dvdinfo")
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")
set(CPACK_RPM_PACKAGE_DESCRIPTION "DVD command-line utilities")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION "video")

set(CPACK_RPM_PACKAGE_NAME "dvdinfo")
set(CPACK_RPM_PACKAGE_LICENSE "GPLv2")
set(CPACK_RPM_PACKAGE_ARCHITECTURE "amd64")

# must be last
include(CPack)
