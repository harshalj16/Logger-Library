#include "debug_log.h"

int main()
{
    LOG_ERROR("System Failure at temp %d", 32);
    LOG_WARN("Warning System at risk");
    LOG_INFO("System params: temp -> %d", 45);

    return 0;
}

