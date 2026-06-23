#include "Gain.h"


Gain::Gain(double gain) : gainValue(gain) {}


double Gain::simulate(double u) {

    return u * gainValue;
}


void Gain::test() {

    Gain gainObj(3.0);  


    double inputs[] = { 1.0, 2.0, 5.0, -1.0, 0.5 };

    std::cout << "Testing Gain class with gain = 3.0\n";
    for (double input : inputs) {
        double output = gainObj.simulate(input);
        std::cout << "Input: " << input << ", Output: " << output << std::endl;
    }
}
