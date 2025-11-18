#include "unit_tests.h"
#include "model.h" 
#include "system.h"
#include <cassert>


void testSystemConstructor() {
    System sys("test", 10.0);
    assert(sys.getName() == "test");
    assert(sys.getValue() == 10.0);
}

void testModelAddSystem() {
    Model model;
    model.createSystem("sys1", 10.0);
    assert(model.getSystems().size() == 1);
    assert(model.getSystems()[0]->getName() == "sys1");
}