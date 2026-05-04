#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "c_speed_test/hosts.h"
#include "c_speed_test/network.h"
#include "c_speed_test/options.h"

const char *help_message() {
    return
    "How to use this program""\n"
    "This program tests only hosts in database""\n"
    "\n"
    "\t-d - tests download speeds for all hosts""\n"
    "\t-d -C country - tests download speeds for all hosts in country""\n"
    "\t-d -c city - tests download speeds for all hosts in city""\n"
    "\t-d -C country -c city - tests download speeds for all hosts in city from country""\n"
    "\t-d -p provider - tests download speeds for all hosts from provider""\n"
    "\t-d -h host - tests download speeds for all hosts from host""\n"
    "\n"
    "\t-du - tests download and upload speeds for all hosts""\n"
    "\t-du -C country - tests download and upload speeds for all hosts in country""\n"
    "\t-du -c city - tests download and upload speeds for all hosts in city""\n"
    "\t-du -C country -c city - tests download and upload speeds for all hosts in city from country""\n"
    "\t-du -p provider - tests download and upload speeds for all hosts from provider""\n"
    "\t-du -h host - tests download and upload speeds for all hosts from host""\n"
    "\n"
    "\t-u - tests upload speeds for all hosts""\n"
    "\t-u -C country - tests upload speeds for all hosts in country""\n"
    "\t-u -c city - tests upload speeds for all hosts in city""\n"
    "\t-u -C country -c city - tests upload speeds for all hosts in city from country""\n"
    "\t-u -p provider - tests upload speeds for all hosts from provider""\n"
    "\t-u -h host - tests upload speeds for all hosts from host""\n"
    "\n"
    "\t-b - finds best host from all hosts""\n"
    "\t-b -C country - finds best host from country""\n"
    "\t-b -c city - finds best host from city""\n"
    "\t-b -C country -c city - finds best host from city in country""\n"
    "\n"
    "\t-f - finds country of every host""\n"
    "\t-f -p provider - finds hosts' locations of provider""\n"
    "\t-f -h host - finds host's location""\n";
}

int country_predicate(const struct HostData *host, const struct OptionData *options) {
    return strcmp(host->country, options->country) == 0;
}
int city_predicate(const struct HostData *host, const struct OptionData *options) {
    return strcmp(host->city, options->city) == 0;
}
int country_city_predicate(const struct HostData *host, const struct OptionData *options) {
    return strcmp(host->country, options->country) == 0 && strcmp(host->city, options->city) == 0;
}
int provider_predicate(const struct HostData *host, const struct OptionData *options) {
    return strcmp(host->provider, options->provider) == 0;
}
int host_predicate(const struct HostData *host, const struct OptionData *options) {
    return strcmp(host->host, options->host) == 0;
}
float exec_function_callback(struct HostData *host, unsigned int index, bool run_down, bool run_up) {
    printf("%d %s\n", index + 1, host->host);
    float down = 0, up = 0;
    if (run_down) {
        down = download_test(host->host);
        if (down > 0)
            printf("Average download speed: %.3f mbit/sec.\n", down);
        else
            printf("Host is unavailable\n");
    }
    if (run_up) {
        up = upload_test(host->host);
        if (up > 0)
            printf("Average upload speed: %.3f mbit/sec.\n", up);
        else
            printf("Host is unavailable\n");
    }
    return down + up;
}
void exec_download_callback(struct HostData *host, unsigned int index) { exec_function_callback(host, index, true, false); }
void exec_upload_download_callback(struct HostData *host, unsigned int index) { exec_function_callback(host, index, true, true); }
void exec_upload_callback(struct HostData *host, unsigned int index) { exec_function_callback(host, index, false, true); }
float test_host_callback(struct HostData *host, unsigned int index) { return exec_function_callback(host, index, true, true); }
void exec_function_filter(struct Hosts *hosts, char *label, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *), void (*callback)(struct HostData *, unsigned int)) {
    printf("%s (%d to test)\n", label, hosts_count_filter(hosts, options, predicate));
    hosts_foreach_filter(hosts, options, predicate, callback);
}
void exec_function(struct Hosts *hosts, char *label, void (*callback)(struct HostData *, unsigned int)) {
    printf("%s (%d to test)\n", label, hosts->count);
    hosts_foreach(hosts, callback);
}
void best_host(struct Hosts *hosts) {
    printf("Looking for best host (%d to test)\n", hosts->count);
    struct HostData *best = hosts_foreach_max(hosts, test_host_callback);
    if (best == NULL) {
        printf("Best host not found\n");
        return;
    }
    printf("Best host is %s\n", best->host);
}
void best_host_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *)) {
    printf("Looking for best host (%d to test)\n", hosts_count_filter(hosts, options, predicate));
    struct HostData *best = hosts_foreach_filter_max(hosts, options, predicate, test_host_callback);
    if (best == NULL) {
        printf("Best host not found\n");
        return;
    }
    printf("Best host is %s\n", best->host);
}
void find_location_callback(struct HostData *host, unsigned int index) {
    printf("%d %s is in ", index + 1, host->host);
    char *loc = location(host->host);
    printf("%s\n", loc);
    free(loc);
}
void find_location(struct Hosts *hosts) {
    printf("Finding locations (%d to test)\n", hosts->count);
    hosts_foreach(hosts, find_location_callback);
}
void find_location_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *)) {
    printf("Finding locations (%d to test)\n", hosts_count_filter(hosts, options, predicate));
    hosts_foreach_filter(hosts, options, predicate, find_location_callback);
}
void execute(struct Hosts *hosts, struct OptionData *options) {
    switch (get_exec_type(options)) {
        case exec_type_dl: exec_function(hosts, "Testing download speeds", exec_download_callback); break;
        case exec_type_dl_country: exec_function_filter(hosts, "Testing download speeds", options, country_predicate, exec_download_callback); break;
        case exec_type_dl_city: exec_function_filter(hosts, "Testing download speeds", options, city_predicate, exec_download_callback); break;
        case exec_type_dl_country_city: exec_function_filter(hosts, "Testing download speeds", options, country_city_predicate, exec_download_callback); break;
        case exec_type_dl_provider: exec_function_filter(hosts, "Testing download speeds", options, provider_predicate, exec_download_callback); break;
        case exec_type_dl_host: exec_function_filter(hosts, "Testing download speeds", options, host_predicate, exec_download_callback); break;
        case exec_type_dul: exec_function(hosts, "Testing download and upload speeds", exec_upload_download_callback); break;
        case exec_type_dul_country: exec_function_filter(hosts, "Testing download and upload speeds", options, country_predicate, exec_upload_download_callback); break;
        case exec_type_dul_city: exec_function_filter(hosts, "Testing download and upload speeds", options, city_predicate, exec_upload_download_callback); break;
        case exec_type_dul_country_city: exec_function_filter(hosts, "Testing download and upload speeds", options, country_city_predicate, exec_upload_download_callback); break;
        case exec_type_dul_provider: exec_function_filter(hosts, "Testing download and upload speeds", options, provider_predicate, exec_upload_download_callback); break;
        case exec_type_dul_host: exec_function_filter(hosts, "Testing download and upload speeds", options, host_predicate, exec_upload_download_callback); break;
        case exec_type_ul: exec_function(hosts, "Testing upload speeds", exec_upload_callback); break;
        case exec_type_ul_country: exec_function_filter(hosts, "Testing upload speeds", options, country_predicate, exec_upload_callback); break;
        case exec_type_ul_city: exec_function_filter(hosts, "Testing upload speeds", options, city_predicate, exec_upload_callback); break;
        case exec_type_ul_country_city: exec_function_filter(hosts, "Testing upload speeds", options, country_city_predicate, exec_upload_callback); break;
        case exec_type_ul_provider: exec_function_filter(hosts, "Testing upload speeds", options, provider_predicate, exec_upload_callback); break;
        case exec_type_ul_host: exec_function_filter(hosts, "Testing upload speeds", options, host_predicate, exec_upload_callback); break;
        case exec_type_best: best_host(hosts); break;
        case exec_type_best_country: best_host_filter(hosts, options, country_predicate); break;
        case exec_type_best_city: best_host_filter(hosts, options, city_predicate); break;
        case exec_type_best_country_city: best_host_filter(hosts, options, country_city_predicate); break;
        case exec_type_loc: find_location(hosts); break;
        case exec_type_loc_provider: find_location_filter(hosts, options, provider_predicate); break;
        case exec_type_loc_host: find_location_filter(hosts, options, host_predicate); break;
        default: printf("%s", help_message()); break;
    }
}
