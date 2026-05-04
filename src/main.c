#include <stdio.h>

#include "c_speed_test/exec.h"
#include "c_speed_test/hosts.h"
#include "c_speed_test/options.h"

int main(int argc, char *argv[]) {
    struct Hosts hosts = construct_hosts();
    struct OptionData options = default_option_data();
    if (hosts.count == 0) {
        printf("Database not found\n");
        goto dealloc;
    }
    if (parse_args(&options, argc, argv))
        execute(&hosts, &options);
    else
        printf("%s", help_message());
dealloc:
    dealloc_hosts(&hosts);
    dealloc_option_data(&options);
    return 0;
}
