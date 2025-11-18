#ifndef FLOW_H
#define FLOW_H

class System;

class Flow {
public:
    Flow(System* source = nullptr, System* target = nullptr);
    
    virtual ~Flow();                           
    Flow(const Flow& other);                 
    Flow& operator=(const Flow& other);      
    Flow(Flow&& other) noexcept;             
    Flow& operator=(Flow&& other) noexcept;

    virtual double execute() = 0;
    
    System* getSource() const;
    void setSource(System* source);
    System* getTarget() const;
    void setTarget(System* target);

    virtual Flow* clone() const = 0;

protected:
    System* source;
    System* target;
};

#endif // FLOW_H