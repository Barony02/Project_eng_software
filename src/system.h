#ifndef SYSTEM_H
#define SYSTEM_H
#include <string>

class System {
public:
    System(const std::string& name = "", double value = 0.0);
    
    virtual ~System();                          
    System(const System& other);                 
    System& operator=(const System& other);     
    System(System&& other) noexcept;            
    System& operator=(System&& other) noexcept; 

    double getValue() const;
    void setValue(double value);
    void updateValue(double difference);
    std::string getName() const;

private:
    std::string name;
    double value;
};

#endif // SYSTEM_H