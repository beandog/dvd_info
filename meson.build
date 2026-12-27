project('dvd_info', 'c', version: '3.0')
cc = meson.get_compiler('c')

m_dep = cc.find_library('m')

libdvdread_dep = dependency('dvdread')
libdvdnav_dep = dependency('dvdnav')
libmpv_dep = dependency('mpv')

executable('dvd_info', [ 'dvd_info.c', 'dvd_open.c', 'dvd_drive.c', 'dvd_vmg_ifo.c', 'dvd_track.c', 'dvd_cell.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_video.c', 'dvd_audio.c', 'dvd_subtitles.c', 'dvd_time.c', 'dvd_json.c', 'dvd_chapter.c', 'dvd_xchap.c', 'dvd_init.c', 'dvd_files.c' ], dependencies: [ libdvdread_dep, libdvdnav_dep, m_dep ], install: true)
install_man('dvd_info.1')

executable('dvd_copy', [ 'dvd_copy.c', 'dvd_drive.c', 'dvd_open.c', 'dvd_vmg_ifo.c', 'dvd_track.c', 'dvd_cell.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_vob.c', 'dvd_audio.c', 'dvd_subtitles.c', 'dvd_time.c', 'dvd_chapter.c'], dependencies: [ libdvdread_dep, libdvdnav_dep, m_dep ], install: true)
install_man('dvd_copy.1')

executable('dvd_backup', [ 'dvd_backup.c', 'dvd_drive.c', 'dvd_open.c', 'dvd_vmg_ifo.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_vob.c' ], dependencies: [ libdvdread_dep, libdvdnav_dep, m_dep ], install: true)
install_man('dvd_backup.1')

if(libmpv_dep.found())
executable('dvd_player', [ 'dvd_player.c', 'dvd_audio.c', 'dvd_cell.c', 'dvd_chapter.c', 'dvd_drive.c', 'dvd_open.c', 'dvd_subtitles.c', 'dvd_time.c', 'dvd_track.c', 'dvd_vmg_ifo.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_video.c', 'dvd_vob.c' ], dependencies: [ libdvdread_dep, libdvdnav_dep, libmpv_dep, m_dep ], install: true)
install_man('dvd_player.1')
endif

executable('dvd_debug', 'dvd_debug.c', dependencies: libdvdread_dep, install: true)

install_data('dvd_rip', install_dir: get_option('bindir'))
install_man('dvd_rip.1')

if(host_machine.system() == 'freebsd')
	install_data('freebsd/dvd_eject', install_dir: get_option('bindir'))
endif
