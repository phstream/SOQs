// File: ini_reader.h
#ifndef INI_READER_H
#define INI_READER_H

typedef struct {
    char* key;
    char* value;
} ini_pair_t;

typedef struct {
    ini_pair_t* pairs;
    int count;
} ini_section_t;

// Load a section from an INI file
ini_section_t* ini_read_section(const char* filename, const char* section);

// Free the memory used by the section
void ini_free_section(ini_section_t *section);

// Helper functions to extract values
const char* ini_get_string(ini_section_t* section, const char* key, const char* default_value);
int ini_get_int(ini_section_t* section, const char* key, int default_value);
int ini_get_bool(ini_section_t* section, const char* key, int default_value);
float ini_get_float(ini_section_t* section, const char* key, float default_value);

#endif // INI_READER_H
