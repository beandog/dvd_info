#include "dvd_files.h"

/**
 * libdvdread supports two ways to access the files directly:
 * - UDFFindFile
 * - DVDFileStat and DVDOpenFile
 * I want to support both in case of issues with reads.
 *
 * Note that on MSYS2, libdvdread returns 0 for nr_parts for almost all
 * the files, so it's not reliable. Regardless, it can be accessed elsewhere
 * and I like this to get a quick look if a file exists and its filesize.
 *
 * The filename would be the name under the VIDEO_TS directory
 */

/*
struct dvd_file_t dvd_file_open(dvd_reader_t *dvdread_dvd, char *dvd_filename) {

	struct dvd_file_t dvd_file;
	dvd_file.filesize = 0;
	dvd_file.filesize_mbs = 0;
	memset(dvd_file.filename, '\0', DVD_FILENAME_LENGTH + 1);

	dvd_file_t *dvdread_file = NULL;
	dvd_read_domain_t dvd_filetype;
	dvd_stat_t dvdread_stat;

	strcpy(dvd_file.filename, dvd_filename);

	mbs = ceil((dvd_udf_file.blocks * DVD_VIDEO_LB_LEN) / 1048576.0);
	dvd_file.filesize_mbs = (uint64_t)mbs;

	return dvd_file;

}
*/

bool dvd_list_files(dvd_reader_t *dvdread_dvd, struct dvd_info dvd) {

	int retval = 0;
	uint16_t title_set;

	off_t size = 0;
	off_t part_size = 0;

	char filename[DVD_FILENAME_LENGTH + 1];
	memset(filename, '\0', DVD_FILENAME_LENGTH + 1);

	dvd_file_t *dvd_file = NULL;

	dvd_read_domain_t dvd_read_domain;

	dvd_stat_t dvd_stat;

	// VIDEO_TS.IFO or VTS_XX_0.IFO (title)
	dvd_read_domain = DVD_READ_INFO_FILE;
	printf("# DVD_READ_INFO_FILE\n");
	for(title_set = 0; title_set <= dvd.video_title_sets; title_set++) {
		retval = DVDFileStat(dvdread_dvd, title_set, dvd_read_domain, &dvd_stat);
		if(title_set == 0) {
			strcpy(filename, "VIDEO_TS.IFO");
		} else {
			sprintf(filename, "VTS_%02d_0.IFO", title_set);
		}
		printf("%s %" PRIu64 "\n", filename, dvd_stat.size);
		// assert(retval == 0);
	}

	// VIDEO_TS.BUP or VTS_XX_0.BUP (title)
	dvd_read_domain = DVD_READ_INFO_BACKUP_FILE;
	printf("# DVD_READ_INFO_BACKUP_FILE\n");
	for(title_set = 0; title_set <= dvd.video_title_sets; title_set++) {
		retval = DVDFileStat(dvdread_dvd, title_set, dvd_read_domain, &dvd_stat);
		if(title_set == 0) {
			strcpy(filename, "VIDEO_TS.BUP");
		} else {
			sprintf(filename, "VTS_%02d_0.BUP", title_set);
		}
		printf("%s %" PRIu64 "\n", filename, dvd_stat.size);
	}

	// VIDEO_TS.VOB or VIDEO_XX_0.VOB (title)
	dvd_read_domain = DVD_READ_MENU_VOBS;
	printf("# DVD_READ_MENU_VOBS\n");
	for(title_set = 0; title_set <= dvd.video_title_sets; title_set++) {
		retval = DVDFileStat(dvdread_dvd, title_set, dvd_read_domain, &dvd_stat);
		if(title_set == 0) {
			strcpy(filename, "VIDEO_TS.VOB");
		} else {
			sprintf(filename, "VTS_%02d_0.VOB", title_set);
		}
		printf("%s %" PRIu64 "\n", filename, dvd_stat.size);
	}

	// VTS_XX_[1-9].VOB (title)
	dvd_read_domain = DVD_READ_TITLE_VOBS;
	printf("# DVD_READ_TITLE_VOBS\n");
	for(title_set = 1; title_set <= dvd.video_title_sets; title_set++) {
		retval = DVDFileStat(dvdread_dvd, title_set, dvd_read_domain, &dvd_stat);
		sprintf(filename, "VTS_%02d_X.VOB", title_set);
		printf("%s %" PRIu64 "\n", filename, dvd_stat.size);
	}

}
