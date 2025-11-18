#include "model.h"
#include "system.h"
#include "flow.h"
#include <vector>
#include <utility>

using namespace std;

Model::Model(const string& name) 
    : name(name), t_start(0), t_end(0), step(1) {}

Model::~Model() {
    clear();
}

void Model::clear() {
    for (Flow* flow : flows) {
        delete flow;
    }
    flows.clear();
    for (System* system : systems) {
        delete system;
    }
    systems.clear();
}

Model::Model(const Model& other) 
    : name(other.name), t_start(other.t_start), t_end(other.t_end), step(other.step) {
    
    for (const System* sys : other.systems) {
        this->systems.push_back(new System(*sys));
    }
    
     for (const Flow* flow : other.flows) {
         this->flows.push_back(flow->clone());
     }
}

Model& Model::operator=(const Model& other) {
    if (this != &other) {
        Model temp(other);
        swap(name, temp.name);
        swap(systems, temp.systems);
        swap(flows, temp.flows);
        swap(t_start, temp.t_start);
        swap(t_end, temp.t_end);
        swap(step, temp.step);
    }
    return *this;
}


System* Model::createSystem(const string& name, double value) {
    System* sys = new System(name, value);
    systems.push_back(sys);
    return sys;
}

void Model::addFlow(Flow* flow) {
    flows.push_back(flow);
}

void Model::setSimulationTime(int start, int end, int step) {
    this->t_start = start;
    this->t_end = end;
    this->step = step;
}

void Model::run() {
    vector<double> flowValues;
    flowValues.resize(flows.size());

    for (int t = t_start; t < t_end; t += step) {
        
        for (size_t i = 0; i < flows.size(); ++i) {
            flowValues[i] = flows[i]->execute();
        }

        for (size_t i = 0; i < flows.size(); ++i) {
            System* source = flows[i]->getSource();
            System* target = flows[i]->getTarget();

            if (source) {
                source->updateValue(-flowValues[i]);
            }
            if (target) {
                target->updateValue(flowValues[i]);
            }
        }
    }
}

string Model::getName() const {
    return name;
}

const vector<System*>& Model::getSystems() const {
    return systems;
}

const vector<Flow*>& Model::getFlows() const {
    return flows;
}