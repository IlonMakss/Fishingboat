#include "Echolot.h"

void Echolot::begin() {
    pinMode(TRIGGER_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
}

int Echolot::getDistance() {
    digitalWrite(TRIGGER_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGGER_PIN, HIGH);
    delayMicroseconds(11);
    digitalWrite(TRIGGER_PIN, LOW);
    tempval1 = pulseIn(ECHO_PIN, HIGH) * 0.0343 / 2;
    delay(500);  // Wait for the sensor to stabilize
    return tempval1;
}

int Echolot::addValue(int newDistance) {
    // Игнорируем явно неверные значения (например, отрицательные или слишком большие)
    if (newDistance <= 0 || newDistance > 500) {  // 500 см - пример максимального расстояния
        return getFilteredValue();                // Возвращаем предыдущее валидное значение
    }

    // Если фильтр еще не инициализирован, заполняем историю текущим значением
    if (!initialized) {
        for (int i = 0; i < FILTER_WINDOW; i++) {
            history[i] = newDistance;
        }
        initialized = true;
        return newDistance;
    }

    // Добавляем новое значение в историю
    history[index] = newDistance;
    index = (index + 1) % FILTER_WINDOW;

    return getFilteredValue();
}

// Получение текущего отфильтрованного значения
int Echolot::getFilteredValue() {
    if (!initialized) return 0;

    // Сортировка истории для медианного фильтра
    float sorted[FILTER_WINDOW];
    memcpy(sorted, history, sizeof(history));

    // Пузырьковая сортировка (для небольших массивов достаточно)
    for (int i = 0; i < FILTER_WINDOW - 1; i++) {
        for (int j = i + 1; j < FILTER_WINDOW; j++) {
            if (sorted[j] < sorted[i]) {
                float temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    // Возвращаем медианное значение
    return sorted[FILTER_WINDOW / 2];
}

// Сброс фильтра
void Echolot::reset() {
    initialized = false;
    index = 0;
}
