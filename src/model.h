#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <string>

class System; 
class Flow;

class Model {
public:
    Model(const std::string& name = "MyModel");
    virtual ~Model();                           
    Model(const Model& other);                 
    Model& operator=(const Model& other);      
    Model(Model&& other) noexcept;             
    Model& operator=(Model&& other) noexcept;  
    
    System* createSystem(const std::string& name, double value);
    void addFlow(Flow* flow);

    void setSimulationTime(int start, int end, int step);
    void run();

    std::string getName() const;
    const std::vector<System*>& getSystems() const;
    const std::vector<Flow*>& getFlows() const;

private:
    void clear(); 

    std::string name;
    std::vector<System*> systems;
    std::vector<Flow*> flows;    

    int t_start;
    int t_end;
    int step;
};

#endif // MODEL_H