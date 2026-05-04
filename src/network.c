#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>

#include <string.h>

#include "c_speed_test/network.h"

static size_t discard_cb(char *ptr, size_t size, size_t nmemb, void *data) {
    (void)ptr;
    (void)data;
    return size * nmemb;
}

float download_test(char* host) {
    CURL *curl;
    CURLcode result;
    char url[512];
    snprintf(url, sizeof(url), "http://%s/random4000x4000.jpg", host);
    curl = curl_easy_init();
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_cb);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-speedchecker/1.0");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    result = curl_easy_perform(curl);
    if(result == CURLE_OK) {
        curl_off_t val;
        result = curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD_T, &val);
        if(result == CURLE_OK)
            return (float)val / 131072;
    }
    curl_easy_cleanup(curl);
    return 0;
}
static size_t upload_read_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t max = size * nmemb;
    size_t *sent = (size_t *)userdata;
    const size_t total = 4 * 1024 * 1024; // 4 MB
    size_t remaining = total - *sent;
    if (remaining == 0)
        return 0;
    if (remaining > max)
        remaining = max;
    memset(ptr, 'A', remaining);
    *sent += remaining;
    return remaining;
}

float upload_test(char *host) {
    CURL *curl;
    CURLcode result;
    char url[512];
    size_t sent = 0;
    snprintf(url, sizeof(url), "http://%s/speedtest/upload.php", host);
    curl = curl_easy_init();
    if (!curl)
        return 0;
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, upload_read_cb);
    curl_easy_setopt(curl, CURLOPT_READDATA, &sent);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)(4 * 1024 * 1024));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_cb);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-speedchecker/1.0");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    result = curl_easy_perform(curl);
    if (result == CURLE_OK) {
        curl_off_t val;
        result = curl_easy_getinfo(curl, CURLINFO_SPEED_UPLOAD_T, &val);
        if (result == CURLE_OK) {
            curl_easy_cleanup(curl);
            return (float)val / 131072;
        }
    }
    curl_easy_cleanup(curl);
    return 0;
}
struct memory {
    char *response;
    size_t size;
};

static size_t write_callback(void *data, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct memory *mem = (struct memory *)userp;

    char *ptr = realloc(mem->response, mem->size + realsize + 1);
    if (!ptr) return 0;

    mem->response = ptr;
    memcpy(&(mem->response[mem->size]), data, realsize);
    mem->size += realsize;
    mem->response[mem->size] = '\0';

    return realsize;
}
static char* resolve_ip(const char *host) {
    char hostname[256];
    strncpy(hostname, host, sizeof(hostname));
    hostname[sizeof(hostname)-1] = 0;

    // Strip port if present
    char *colon = strchr(hostname, ':');
    if (colon) *colon = 0;

    struct addrinfo hints = {0}, *res = NULL;
    hints.ai_family = AF_INET;

    if (getaddrinfo(hostname, NULL, &hints, &res) != 0)
        return NULL;

    struct sockaddr_in *addr = (struct sockaddr_in *)res->ai_addr;
    char *ip = strdup(inet_ntoa(addr->sin_addr));

    freeaddrinfo(res);
    return ip;
}
char* location(const char *host) {
    char *ip = resolve_ip(host);
    if (!ip) return strdup("Unknown");

    char url[256];
    snprintf(url, sizeof(url), "http://ip-api.com/json/%s?fields=country", ip);
    free(ip);

    CURL *curl = curl_easy_init();
    if (!curl) return strdup("Unknown");

    struct memory chunk = {0};

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || chunk.size == 0) {
        free(chunk.response);
        return strdup("Unknown");
    }

    // JSON looks like: {"country":"Albania"}
    char *country = NULL;
    char *p = strstr(chunk.response, "\"country\":\"");
    if (p) {
        p += strlen("\"country\":\"");
        char *end = strchr(p, '"');
        if (end) {
            size_t len = end - p;
            country = malloc(len + 1);
            strncpy(country, p, len);
            country[len] = 0;
        }
    }

    free(chunk.response);

    if (!country) return strdup("Unknown");
    return country;
}
