#ifndef C_SPEED_TEST_EXEC_H
#define C_SPEED_TEST_EXEC_H
#include "c_speed_test/hosts.h"
#include "c_speed_test/options.h"
const char *help_message();
void execute(struct Hosts *hosts, struct OptionData *options);
#endif
