#pragma 
#include "SisoObject.h"
#include <iostream>


class Gain : public SisoObject {

public:
    Gain(double gain);


    double simulate(double u) override;


    static void test();


    ~Gain() override {}

private:
    double gainValue;


};




