#ifndef C_SPEED_TEST_HOSTS_H
#define C_SPEED_TEST_HOSTS_H

#include "c_speed_test/options.h"

struct HostData {
    char *country, *city, *provider, *host;
};
struct HostData construct_host_data(char *country, char *city, char *provider, char *host);
void dealloc_host_data(struct HostData *data);

struct Hosts {
    struct HostData* hosts;
    unsigned int count;
};
struct Hosts construct_hosts();
void dealloc_hosts(struct Hosts *hosts);
void hosts_foreach(struct Hosts *hosts, void(*fnc)(struct HostData*, unsigned int));
void hosts_foreach_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *), void (*fnc)(struct HostData *, unsigned int));
struct HostData *hosts_foreach_max(struct Hosts *hosts, float (*fnc)(struct HostData *, unsigned int));
struct HostData *hosts_foreach_filter_max(struct Hosts *hosts, const struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *), float (*fnc)(struct HostData *, unsigned int));
unsigned int hosts_count_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *));
#endif
