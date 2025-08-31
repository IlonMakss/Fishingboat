#ifndef ECHOLOT_H
#define ECHOLOT_H
#define TRIGGER_PIN D0
#define ECHO_PIN D1
#include <Arduino.h>

class Echolot {
   public:
    void begin();
    int getDistance();
    int addValue(int newDistance);
    int getFilteredValue();
    void reset();

   private:
    static const int FILTER_WINDOW = 5;  // Размер окна фильтра
    int history[FILTER_WINDOW];          // История предыдущих значений
    int index = 0;                       // Текущий индекс в истории
    bool initialized = false;
    int tempval1;
};

#endif
