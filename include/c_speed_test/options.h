#ifndef C_SPEED_TEST_OPTIONS_H
#define C_SPEED_TEST_OPTIONS_H

#include <stdbool.h>

struct OptionData {
    bool download, upload, best_server, location;
    char *country, *city, *provider, *host;
};

struct OptionData default_option_data();
void dealloc_option_data(struct OptionData * data);

bool parse_args(struct OptionData * const data, int argc, char **argv);
#define enum_class(name, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y) enum name { name##_##a, name##_##b, name##_##c, name##_##d, name##_##e, name##_##f, name##_##g, name##_##h, name##_##i, name##_##j, name##_##k, name##_##l, name##_##m, name##_##n, name##_##o, name##_##p, name##_##q, name##_##r, name##_##s, name##_##t, name##_##u, name##_##v, name##_##w, name##_##x, name##_##y, name##_none }
enum_class(exec_type, dl, dl_country, dl_city, dl_country_city, dl_provider, dl_host, dul, dul_country, dul_city, dul_country_city, dul_provider, dul_host, ul, ul_country, ul_city, ul_country_city, ul_provider, ul_host, best, best_country, best_city, best_country_city, loc, loc_provider, loc_host);
#undef enum_class
enum exec_type get_exec_type(struct OptionData * const data);
#endif
