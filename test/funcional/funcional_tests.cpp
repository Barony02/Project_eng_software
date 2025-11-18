#include "funcional_tests.h"

#include "model.h"
#include "system.h"
#include "flow.h"
#include <iostream>
#include <cassert>
#include <cmath>

using namespace std;

class ExponentialFlow : public Flow {
public:
    ExponentialFlow(System* src, System* tgt) : Flow(src, tgt) {}
    
    virtual double execute() override {
        return 0.01 * getSource()->getValue(); 
    }
    
    virtual ExponentialFlow* clone() const override {
        return new ExponentialFlow(*this);
    }
};

class LogisticFlow : public Flow {
private:
    double pmax_val; 
public:
    LogisticFlow(System* src, System* tgt, double max) : Flow(src, tgt) {
        this->pmax_val = max;
    }
    
    virtual double execute() override {
        double p2_val = getTarget()->getValue();
        
        return 0.01 * p2_val * (1.0 - (p2_val / 70.0)); 
    }
    
    virtual LogisticFlow* clone() const override {
        return new LogisticFlow(*this);
    }
};

class ComplexFlow : public Flow {
public:
    ComplexFlow(System* src, System* tgt) : Flow(src, tgt) {}
    
    virtual double execute() override {
        return 0.01 * getSource()->getValue();
    }
    
    virtual ComplexFlow* clone() const override {
        return new ComplexFlow(*this);
    }
};

void exponentialFuncionalTest() {
    cout << "Executando Teste Funcional: Exponencial..." << endl;
    
    Model model;
    System* pop1 = model.createSystem("pop1", 100.0); 
    System* pop2 = model.createSystem("pop2", 0.0);   
    model.addFlow(new ExponentialFlow(pop1, pop2));
    
    model.setSimulationTime(0, 100, 1);
    model.run();

    double p1_final = pop1->getValue();
    double p2_final = pop2->getValue();
    
    double p1_expected = 36.6032; 
    double p2_expected = 63.3968;

    cout << "  pop1 final: " << p1_final << endl;
    cout << "  pop2 final: " << p2_final << endl;

    assert(fabs(p1_final - p1_expected) < 0.001);
    assert(fabs(p2_final - p2_expected) < 0.001);
    
    cout << "Teste Exponencial: APROVADO" << endl;
}


void logisticalFuncionalTest() {
    cout << "Executando Teste Funcional: Logistico..." << endl;
    
    Model model;
    System* p1 = model.createSystem("p1", 100.0); 
    System* p2 = model.createSystem("p2", 10.0);   
    
    model.addFlow(new LogisticFlow(p1, p2, 70.0));
    
    model.setSimulationTime(0, 100, 1);
    model.run();
    
    double p1_final = p1->getValue();
    double p2_final = p2->getValue();

    cout << "  p1 final: " << p1_final << endl;
    cout << "  p2 final: " << p2_final << endl;
    
    assert(fabs(p1_final - 88.2167) < 0.001);
    assert(fabs(p2_final - 21.7833) < 0.001);
    
    cout << "Teste Logistico: APROVADO" << endl;
}


void complexFuncionalTest() {
    cout << "Executando Teste Funcional: Complexo..." << endl;
    
    Model model;
    System* q1 = model.createSystem("Q1", 100.0);
    System* q2 = model.createSystem("Q2", 0.0);
    System* q3 = model.createSystem("Q3", 100.0);
    System* q4 = model.createSystem("Q4", 0.0);
    System* q5 = model.createSystem("Q5", 0.0);
    
    model.addFlow(new ComplexFlow(q1, q2)); // f
    model.addFlow(new ComplexFlow(q1, q3)); // g
    model.addFlow(new ComplexFlow(q2, q5)); // r
    model.addFlow(new ComplexFlow(q2, q3)); // t
    model.addFlow(new ComplexFlow(q3, q4)); // u
    model.addFlow(new ComplexFlow(q4, q1)); // v
    
    model.setSimulationTime(0, 100, 1);
    model.run();
    
    double sum = q1->getValue() + q2->getValue() + q3->getValue() + 
                 q4->getValue() + q5->getValue();
    
    cout << "  Q1 final: " << q1->getValue() << endl;
    cout << "  Q2 final: " << q2->getValue() << endl;
    cout << "  Q3 final: " << q3->getValue() << endl;
    cout << "  Q4 final: " << q4->getValue() << endl;
    cout << "  Q5 final: " << q5->getValue() << endl;
    cout << "  Soma final: " << sum << " (Esperado: 200.0)" << endl;

    assert(fabs(q1->getValue() - 31.8513) < 0.0001);
    assert(fabs(q2->getValue() - 18.4003) < 0.0001);
    assert(fabs(q3->getValue() - 77.1143) < 0.0001);
    assert(fabs(q4->getValue() - 56.1728) < 0.0001);
    assert(fabs(q5->getValue() - 16.4612) < 0.0001);
    assert(fabs(sum - 200.0) < 0.001);
    
    cout << "Teste Complexo: APROVADO!" << endl;
}