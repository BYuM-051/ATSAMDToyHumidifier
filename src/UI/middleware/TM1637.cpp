#include "TM1637.hpp"

#include <atomic>
using std::atomic_bool;

static atomic_bool sevenSegmentReady{false};

bool tm1637Update(uint8_t *data, uint8_t length)
{
    return true;
}
bool tm1637Clear(void)
{
    return tm1637Update(nullptr, 0);
}
void tm1637Init(void *pvParameters)
{
    
}
void tm1637Ceremony(void *pvParameters)
{
    
}
bool isSevenSegmentReady(void)
{
    return sevenSegmentReady;
}