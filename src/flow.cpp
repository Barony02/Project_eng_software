#include "flow.h"
#include "system.h"
#include <utility> 

using namespace std;

Flow::Flow(System* source, System* target) : source(source), target(target) {}

Flow::~Flow() {}

Flow::Flow(const Flow& other) : source(other.source), target(other.target) {}

Flow& Flow::operator=(const Flow& other) {
    if (this != &other) {
        source = other.source;
        target = other.target;
    }
    return *this;
}



System* Flow::getSource() const {
    return source;
}

void Flow::setSource(System* source) {
    this->source = source;
}

System* Flow::getTarget() const {
    return target;
}

void Flow::setTarget(System* target) {
    this->target = target;
}