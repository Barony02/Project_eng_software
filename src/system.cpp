#include "system.h"
#include <utility> 

using namespace std;

System::System(const string& name, double value) : name(name), value(value) {}

System::~System() {}

System::System(const System& other) : name(other.name), value(other.value) {}

System& System::operator=(const System& other) {
    if (this != &other) {
        System temp(other);
        swap(name, temp.name);
        swap(value, temp.value);
    }
    return *this;
}


double System::getValue() const {
    return value;
}

void System::setValue(double value) {
    this->value = value;
}

void System::updateValue(double difference) {
    this->value += difference;
}

string System::getName() const {
    return name;
}