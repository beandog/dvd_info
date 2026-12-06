#include "dvd_udf.h"

struct dvd_udf_file_t dvd_udf_file_open(dvd_reader_t *dvdread_dvd, char *udf_filename) {

	uint32_t dvdread_udf_block = 0;
	uint32_t dvdread_udf_size = 0;

	struct dvd_udf_file_t dvd_udf_file;

	memset(dvd_udf_file.filename, '\0', PATH_MAX);
	strncpy(dvd_udf_file.filename, udf_filename, PATH_MAX);
	dvd_udf_file.starting_block = 0;
	dvd_udf_file.blocks = 0;
	dvd_udf_file.filesize = 0;
	dvd_udf_file.filesize_mbs = 0;

	dvdread_udf_block = UDFFindFile(dvdread_dvd, udf_filename, &dvdread_udf_size);

	if(dvdread_udf_size > 0) {

		double mbs = 0.0;

		dvd_udf_file.starting_block = (uint64_t)dvdread_udf_block;

		dvd_udf_file.filesize = (uint64_t)dvdread_udf_size;
		dvd_udf_file.blocks = dvd_udf_file.filesize / DVD_VIDEO_LB_LEN;

		mbs = ceil((dvd_udf_file.blocks * DVD_VIDEO_LB_LEN) / 1048576.0);
		dvd_udf_file.filesize_mbs = (uint64_t)mbs;

	}

	return dvd_udf_file;

}

bool dvd_udf_title(char *dest_str, dvd_reader_t *dvdread_dvd) {

	char dvd_udf_title[DVD_UDF_TITLE + 1];
	memset(dvd_udf_title, '\0', sizeof(dvd_udf_title));

	unsigned char dvd_udf_volume_title[DVD_UDF_VOLUME_TITLE + 1];
	memset(dvd_udf_volume_title, '\0', sizeof(dvd_udf_volume_title));

	int retval = -1;

	retval = DVDUDFVolumeInfo(dvdread_dvd, dvd_udf_title, DVD_TITLE, dvd_udf_volume_title, DVD_UDF_VOLUME_TITLE);

	if(retval == -1)
		return false;

	strncpy(dest_str, dvd_udf_title, DVD_UDF_TITLE);

	return true;

}

bool dvd_udf_volume_title(unsigned char *dest_str, dvd_reader_t *dvdread_dvd) {

	char dvd_udf_title[DVD_UDF_TITLE + 1];
	memset(dvd_udf_title, '\0', sizeof(dvd_udf_title));

	unsigned char dvd_udf_volume_title[DVD_UDF_VOLUME_TITLE + 1];
	memset(dvd_udf_volume_title, '\0', sizeof(dvd_udf_volume_title));

	int retval = -1;

	retval = DVDUDFVolumeInfo(dvdread_dvd, dvd_udf_title, DVD_TITLE, dvd_udf_volume_title, DVD_UDF_VOLUME_TITLE);

	if(retval == -1)
		return false;

	// strncpy doesn't like unsigned chars
	memcpy(dest_str, dvd_udf_volume_title, DVD_UDF_VOLUME_TITLE);

	return true;

}
