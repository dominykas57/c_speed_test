#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "cJSON/cJSON.h"

#include "c_speed_test/hosts.h"
#include "c_speed_test/options.h"
#include "c_speed_test/utils.h"

struct HostData construct_host_data(char *country, char *city, char *provider, char *host) {
    return (struct HostData){
        .country = portable_strdup(country),
        .city = portable_strdup(city),
        .provider = portable_strdup(provider),
        .host = portable_strdup(host)
    };
}
#define checked_free(char_ptr) do { if (char_ptr) { free(char_ptr); char_ptr = NULL; }} while(0)
void dealloc_host_data(struct HostData * data) {
    checked_free(data->country);
    checked_free(data->city);
    checked_free(data->provider);
    checked_free(data->host);
}
#undef checked_free

char *read_entire_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        return NULL;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long size = ftell(f);
    if (size < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    char *buffer = malloc(size + 1);
    if (!buffer) {
        fclose(f);
        return NULL;
    }
    size_t read_bytes = fread(buffer, 1, size, f);
    fclose(f);
    if (read_bytes != (size_t)size) {
        free(buffer);
        return NULL;
    }
    buffer[size] = '\0';
    return buffer;
}

struct Hosts construct_hosts() {
    struct Hosts result;
    result.hosts = NULL;
    result.count = 0;

    char* json_data = read_entire_file("speedtest_server_list 1.json");
    if (!json_data) {
        return result;
    }

    cJSON *root = cJSON_Parse(json_data);
    if (!root) {
        return result;
    }

    int count = cJSON_GetArraySize(root);
    result.hosts = malloc(sizeof(struct HostData) * count);
    result.count = count;

    for (int i = 0; i < count; i++) {
        cJSON *item = cJSON_GetArrayItem(root, i);

        const char *country  = cJSON_GetObjectItem(item, "country")->valuestring;
        const char *city     = cJSON_GetObjectItem(item, "city")->valuestring;
        const char *provider = cJSON_GetObjectItem(item, "provider")->valuestring;
        const char *host     = cJSON_GetObjectItem(item, "host")->valuestring;

        result.hosts[i] = construct_host_data(
            (char*)country,
            (char*)city,
            (char*)provider,
            (char*)host
        );
    }

    cJSON_Delete(root);
    return result;
}
void dealloc_hosts(struct Hosts *hosts) {
    if (!hosts || !hosts->hosts) return;

    for (unsigned int i = 0; i < hosts->count; i++) {
        dealloc_host_data(&hosts->hosts[i]);
    }
    free(hosts->hosts);
    hosts->hosts = NULL;
    hosts->count = 0;
}
void hosts_foreach(struct Hosts *hosts, void (*fnc)(struct HostData *, unsigned int)) {
    for (unsigned int i = 0; i < hosts->count; i++) {
        fnc(&hosts->hosts[i], i);
    }
}
void hosts_foreach_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *), void (*fnc)(struct HostData *, unsigned int)) {
    unsigned int index = 0;
    for (unsigned int i = 0; i < hosts->count; i++) {
        if (predicate(&hosts->hosts[i], options)) {
            fnc(&hosts->hosts[i], index);
            index += 1;
        }
    }
}
struct HostData *hosts_foreach_max(struct Hosts *hosts, float (*fnc)(struct HostData *, unsigned int)) {
    float max = 0;
    struct HostData *result = NULL;
    for (unsigned int i = 0; i < hosts->count; i++) {
        float t = fnc(&hosts->hosts[i], i);
        if (t > max) {
            max = t;
            result = &hosts->hosts[i];
        }
    }
    return result;
}
struct HostData *hosts_foreach_filter_max(struct Hosts *hosts, const struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *), float (*fnc)(struct HostData *, unsigned int)) {
    float max = 0;
    struct HostData *result = NULL;
    for (unsigned int i = 0; i < hosts->count; i++) {
        if (!predicate(&hosts->hosts[i], options))
            continue;
        float t = fnc(&hosts->hosts[i], i);
        if (t > max) {
            max = t;
            result = &hosts->hosts[i];
        }
    }
    return result;
}
unsigned int hosts_count_filter(struct Hosts *hosts, struct OptionData *options, int (*predicate)(const struct HostData *, const struct OptionData *)) {
    unsigned int index = 0;
    for (unsigned int i = 0; i < hosts->count; i++) {
        if (predicate(&hosts->hosts[i], options)) {
            index += 1;
        }
    }
    return index;
}
