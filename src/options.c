#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#include "c_speed_test/options.h"
#include "c_speed_test/utils.h"

void set_download(struct OptionData * const data) { data->download = true; }
void set_upload(struct OptionData * const data) { data->upload = true; }
void set_best_server(struct OptionData * const data) { data->best_server = true; }
void set_location(struct OptionData * const data) { data->location = true; }
void set_country(struct OptionData * const data, char * country) { data->country = portable_strdup(country); }
void set_city(struct OptionData * const data, char * city) { data->city = portable_strdup(city); }
void set_provider(struct OptionData * const data, char * provider) { data->provider = portable_strdup(provider); }
void set_host(struct OptionData * const data, char * host) { data->host = portable_strdup(host); }

#define checked_free(char_ptr) do { if (char_ptr) { free(char_ptr); char_ptr = NULL; }} while(0)
void dealloc_option_data(struct OptionData * data) {
    checked_free(data->country);
    checked_free(data->city);
    checked_free(data->provider);
    checked_free(data->host);
}
#undef checked_free

struct OptionData default_option_data() {
    return (struct OptionData){
        .download = false,
        .upload = false,
        .best_server = false,
        .location = false,
        .country = NULL,
        .city = NULL,
        .provider = NULL,
        .host = NULL
    };
}

bool parse_args(struct OptionData *const data, int argc, char **argv) {
    int opt;
    optind = 1;
    while ((opt = getopt(argc, argv, "dubfC:c:p:h:")) != -1) {
        switch (opt) {
            case 'd': set_download(data); break;
            case 'u': set_upload(data); break;
            case 'b': set_best_server(data); break;
            case 'f': set_location(data); break;
            case 'C': set_country(data, optarg); break;
            case 'c': set_city(data, optarg); break;
            case 'p': set_provider(data, optarg); break;
            case 'h': set_host(data, optarg); break;
            case ':':
            case '?': return false;
        }
    }
    return true;
}
bool dl_only(struct OptionData * const data) { return data->download && !data->upload && !data->best_server && !data->location; }
bool dul_only(struct OptionData * const data) { return data->download && data->upload && !data->best_server && !data->location; }
bool ul_only(struct OptionData * const data) { return !data->download && data->upload && !data->best_server && !data->location; }
bool best_only(struct OptionData * const data) { return !data->download && !data->upload && data->best_server && !data->location; }
bool location_only(struct OptionData * const data) { return !data->download && !data->upload && !data->best_server && data->location; }
bool empty_strings(struct OptionData * const data) { return data->country == NULL && data->city == NULL && data->provider == NULL && data->host == NULL;}
bool country_only(struct OptionData * const data) { return data->country != NULL && data->city == NULL && data->provider == NULL && data->host == NULL;}
bool city_only(struct OptionData * const data) { return data->country == NULL && data->city != NULL && data->provider == NULL && data->host == NULL;}
bool country_city(struct OptionData * const data) { return data->country != NULL && data->city != NULL && data->provider == NULL && data->host == NULL; }
bool provider_only(struct OptionData * const data) { return data->country == NULL && data->city == NULL && data->provider != NULL && data->host == NULL;}
bool host_only(struct OptionData * const data) { return data->country == NULL && data->city == NULL && data->provider == NULL && data->host != NULL;}
enum exec_type get_exec_type(struct OptionData * const data) {
    if (dl_only(data) && empty_strings(data)) {
        return exec_type_dl;
    } else if (dl_only(data) && country_only(data)) {
        return exec_type_dl_country;
    } else if (dl_only(data) && city_only(data)) {
        return exec_type_dl_city;
    } else if (dl_only(data) && country_city(data)) {
        return exec_type_dl_country_city;
    } else if (dl_only(data) && provider_only(data)) {
        return exec_type_dl_provider;
    } else if (dl_only(data) && host_only(data)) {
        return exec_type_dl_host;
    } else if (dul_only(data) && empty_strings(data)) {
        return exec_type_dul;
    } else if (dul_only(data) && country_only(data)) {
        return exec_type_dul_country;
    } else if (dul_only(data) && city_only(data)) {
        return exec_type_dul_city;
    } else if (dul_only(data) && country_city(data)) {
        return exec_type_dul_country_city;
    } else if (dul_only(data) && provider_only(data)) {
        return exec_type_dul_provider;
    } else if (dul_only(data) && host_only(data)) {
        return exec_type_dul_host;
    } else if (ul_only(data) && empty_strings(data)) {
        return exec_type_ul;
    } else if (ul_only(data) && country_only(data)) {
        return exec_type_ul_country;
    } else if (ul_only(data) && city_only(data)) {
        return exec_type_ul_city;
    } else if (ul_only(data) && country_city(data)) {
        return exec_type_ul_country_city;
    } else if (ul_only(data) && provider_only(data)) {
        return exec_type_ul_provider;
    } else if (ul_only(data) && host_only(data)) {
        return exec_type_ul_host;
    } else if (best_only(data) && empty_strings(data)) {
        return exec_type_best;
    } else if (best_only(data) && country_only(data)) {
        return exec_type_best_country;
    } else if (best_only(data) && city_only(data)) {
        return exec_type_best_city;
    } else if (best_only(data) && country_city(data)) {
        return exec_type_best_country_city;
    } else if (location_only(data) && empty_strings(data)) {
        return exec_type_loc;
    } else if (location_only(data) && provider_only(data)) {
        return exec_type_loc_provider;
    } else if (location_only(data) && host_only(data)) {
        return exec_type_loc_host;
    } else {
        return exec_type_none;
    }
}
