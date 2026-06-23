#include "ConnectedSystem.h"
#include "ArxModel.h"
#include <iostream>

ConnectedSystem::ConnectedSystem(bool parallel)
    : m_parallel(parallel) {}

void ConnectedSystem::addComponent(std::shared_ptr<SisoObject> newItem) {
    components.push_back(newItem);
}

void ConnectedSystem::removeComponent() {
    if (!components.empty())
        components.pop_back();
}

void ConnectedSystem::setConnectionType(bool parallel) {
    m_parallel = parallel;
}

double ConnectedSystem::simulate(double input) {
    if (components.empty()) return 0.0;

    if (m_parallel) {
        // Parallel connection: sum up outputs of all components
        double output = 0.0;
        for (const auto& component : components) {
            output += component->simulate(input);
        }
        return output;
    }
    else {
        // Series connection: pass output of one as input to the next
        double output = input;
        for (const auto& component : components) {
            output = component->simulate(output);
        }
        return output;
    }
}

void ConnectedSystem::test_simulateParallel()
{
    // signature of the test:
    std::cerr << "ConnectedSystem (in parallel) -> simulate() test:\n";
    try
    {
        // define a connected system:
        ConnectedSystem testInstance(true);
        testInstance.addComponent(std::shared_ptr<SisoObject>(new ArxModel({ -0.5 }, { 0.7 }, 1, 1e-6)));
        testInstance.addComponent(std::shared_ptr<SisoObject>(new ArxModel({ -0.3 }, { 0.3 }, 2, 1e-6)));

        // define signals:
        double in = 1.0;  // input = all 1's (unit step)
        // expected output sequence:
        std::vector<double> expectedOut =
        { 0.0,    0.7000, 1.3500, 1.6150, 1.7295, 1.7813, 1.8057, 1.8173, 1.8230, 1.8258,
         1.8272, 1.8279, 1.8282, 1.8284, 1.8285, 1.8285, 1.8286, 1.8286, 1.8286, 1.8286 };
        const size_t ITER_COUNT = expectedOut.size();
        std::vector<double> actualOut(ITER_COUNT);   // actual output sequence from the simulation

        // simulate the model:
        for (size_t i = 0; i < ITER_COUNT; i++)
            actualOut[i] = testInstance.simulate(in);

        // validate, report test result:
        if (compareSequences(expectedOut, actualOut))
            std::cerr << "OK!\n";
        else
        {
            std::cerr << "FAIL!\n";
            reportErrorInSequence(expectedOut, actualOut);
        }
    }
    catch (...)
    {
        std::cerr << "INTERRUPTED! (unexpected exception)\n";
    }
    std::cerr << std::endl;
}


void ConnectedSystem::test_simulateSerial()
{
    // signature of the test:
    std::cerr << "ConnectedSystem (in series) -> simulate() test:\n";
    try
    {
        // define a connected system:
        ConnectedSystem testInstance(false);
        testInstance.addComponent(std::shared_ptr<SisoObject>(new ArxModel({ -0.5 }, { 0.7 }, 1, 1e-6)));
        testInstance.addComponent(std::shared_ptr<SisoObject>(new ArxModel({ -0.3 }, { 0.3 }, 2, 1e-6)));

        // define signals:
        double in = 1.0;  // input = all 1's (unit step)
        // expected output sequence:
        std::vector<double> expectedOut =
        { 0.0,    0.0,    0.0,    0.2100, 0.3780, 0.4809, 0.5380, 0.5683, 0.5839, 0.5919,
         0.5959, 0.5980, 0.5990, 0.5995, 0.5997, 0.5999, 0.5999, 0.6000, 0.6000, 0.6000 };
        const size_t ITER_COUNT = expectedOut.size();
        std::vector<double> actualOut(ITER_COUNT);   // actual output sequence from the simulation

        // simulate the model:
        for (size_t i = 0; i < ITER_COUNT; i++)
            actualOut[i] = testInstance.simulate(in);

        // validate, report test result:
        if (compareSequences(expectedOut, actualOut))
            std::cerr << "OK!\n";
        else
        {
            std::cerr << "FAIL!\n";
            reportErrorInSequence(expectedOut, actualOut);
        }
    }
    catch (...)
    {
        std::cerr << "INTERRUPTED! (unexpected exception)\n";
    }
    std::cerr << std::endl;
}
void ConnectedSystem::test_simulateNested() {
    std::cerr << "ConnectedSystem (nested) -> simulate() test:\n";
    try {
        auto nestedSystem = std::make_shared<ConnectedSystem>(false);
        nestedSystem->addComponent(std::make_shared<ArxModel>(std::vector<double>{0.5}, std::vector<double>{0.7}, 3, 0));
        nestedSystem->addComponent(std::make_shared<ArxModel>(std::vector<double>{0.3}, std::vector<double>{0.3}, 4, 0));


        ConnectedSystem testInstance(true);
        testInstance.addComponent(std::make_shared<ArxModel>(std::vector<double>{-0.5}, std::vector<double>{0.7}, 1, 0));
        testInstance.addComponent(std::make_shared<ArxModel>(std::vector<double>{-0.3}, std::vector<double> { 0.3 }, 2, 0));
        testInstance.addComponent(nestedSystem);

        std::vector<double> expectedOut = { 0, 0.7000, 1.3500, 1.6150, 1.7295, 1.7813, 1.8057, 2.0273, 1.8650, 1.9707,
                                           1.9150, 1.9459, 1.9306, 1.9388, 1.9348, 1.9369, 1.9359, 1.9364, 1.9362, 1.9363,
                                           1.9362, 1.9363, 1.9363, 1.9363, 1.9363 };
        const size_t ITER_COUNT = expectedOut.size();
        std::vector<double> actualOut(ITER_COUNT);

        double in = 1.0;
   
        for (size_t i = 0; i < ITER_COUNT; i++) {
            actualOut[i] = testInstance.simulate(in);
            std::cerr << "Step " << i << ": " << actualOut[i] << std::endl;
        }
        if (compareSequences(expectedOut, actualOut))
            std::cerr << "OK!\n";
        else {
            std::cerr << "FAIL!\n";
            reportErrorInSequence(expectedOut, actualOut);
        }
    }
    catch (...) {
        std::cerr << "INTERRUPTED! (unexpected exception)\n";
    }
    std::cerr << std::endl;
}

