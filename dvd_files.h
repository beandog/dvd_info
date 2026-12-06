#ifndef DVD_INFO_FILES_H
#define DVD_INFO_FILES_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <dvdread/dvd_reader.h>
#include "dvd_open.h"
#include "dvd_specs.h"

// Use FILENAME that would be under VIDEO_TS directory
struct dvd_file_t {
	char filename[DVD_FILENAME_LENGTH + 1];
	uint64_t filesize;
	uint64_t filesize_mbs;
};

// struct dvd_file_t dvd_file_open(dvd_reader_t *dvdread_dvd, char *dvd_filename);

// List the files and their sizes
bool dvd_list_files(dvd_reader_t *, struct dvd_info);

#endif
