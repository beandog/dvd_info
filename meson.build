project('dvd_info', 'c')
cc = meson.get_compiler('c')

m_dep = cc.find_library('m', required: false)

libdvdcss_dep = dependency('libdvdcss')
libdvdread_dep = dependency('dvdread')
libdvdnav_dep = dependency('dvdnav')

executable('dvd_info', [ 'dvd_info.c', 'dvd_open.c', 'dvd_drive.c', 'dvd_vmg_ifo.c', 'dvd_track.c', 'dvd_cell.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_video.c', 'dvd_audio.c', 'dvd_subtitles.c', 'dvd_time.c', 'dvd_json.c', 'dvd_chapter.c', 'dvd_xchap.c', 'dvd_init.c' ], dependencies: [ libdvdcss_dep, libdvdread_dep, m_dep ], install: true)

executable('dvd_copy', [ 'dvd_copy.c', 'dvd_drive.c', 'dvd_open.c', 'dvd_vmg_ifo.c', 'dvd_track.c', 'dvd_cell.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_vob.c', 'dvd_audio.c', 'dvd_subtitles.c', 'dvd_time.c', 'dvd_chapter.c'], dependencies: [ libdvdcss_dep, libdvdread_dep, m_dep ], install: true)

executable('dvd_backup', [ 'dvd_backup.c', 'dvd_drive.c', 'dvd_open.c', 'dvd_vmg_ifo.c', 'dvd_vts.c', 'dvd_udf.c', 'dvd_vob.c' ], dependencies: [ libdvdcss_dep, libdvdread_dep, m_dep ], install: true)

executable('dvd_debug', 'dvd_debug.c', dependencies: [ libdvdcss_dep, libdvdread_dep ], install: true)
