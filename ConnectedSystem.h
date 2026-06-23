#ifndef CONNECTEDSYSTEM_H
#define CONNECTEDSYSTEM_H

#include "SisoObject.h"
#include <vector>
#include <memory>

class ConnectedSystem : public SisoObject {
private:
    std::vector<std::shared_ptr<SisoObject>> components;
    bool m_parallel;

public:
   
    explicit ConnectedSystem(bool parallel = false);

  
    void addComponent(std::shared_ptr<SisoObject> newItem);
    void removeComponent();

    
    void setConnectionType(bool parallel);

    
    double simulate(double input) override;

   
    static void test_simulateParallel();
    static void test_simulateSerial();
    static void test_simulateNested();
};

#endif 


