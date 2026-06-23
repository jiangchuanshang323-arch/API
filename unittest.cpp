//#include "generator.h"
//#include <windows.h>
//#include <iostream>
//#include <sstream>
//
//class GeneratorBaseTest {
//public:
//    static void testConstantValue() {
//        GeneratorBase base(5.0);
//        double result = base.simulate();
//        double expected = 5.0;
//
//        if (std::abs(result - expected) < 1e-6) {
//            MessageBoxA(NULL, "GeneratorBase test passed.", "Test Result", MB_OK);
//        }
//        else {
//            MessageBoxA(NULL, "GeneratorBase test failed.", "Test Result", MB_OK);
//        }
//    }
//};
//
//class GeneratorNoiseTest {
//public:
//    static void testNoise() {
//        auto base = std::make_unique<GeneratorBase>(5.0);
//        GeneratorNoise noiseGen(std::move(base), 1.0);
//        double result = noiseGen.simulate();
//
//        // Since noise is random, the result won't be exactly 5.0
//        // We expect the result to be close to 5.0 but with noise variation.
//        if (std::abs(result - 5.0) < 2.0) {
//            MessageBoxA(NULL, "GeneratorNoise test passed.", "Test Result", MB_OK);
//        }
//        else {
//            MessageBoxA(NULL, "GeneratorNoise test failed.", "Test Result", MB_OK);
//        }
//    }
//};
//
//class GeneratorSineTest {
//public:
//    static void testSineWave() {
//        auto base = std::make_unique<GeneratorBase>(0.0);
//        GeneratorSine sineGen(std::move(base), 1.0, 3.14159 / 2); // sine wave with pi/2 frequency
//
//        double result = sineGen.simulate();
//        double expected = 1.0;
//
//        if (std::abs(result - expected) < 1e-6) {
//            MessageBoxA(NULL, "GeneratorSine test passed.", "Test Result", MB_OK);
//        }
//        else {
//            MessageBoxA(NULL, "GeneratorSine test failed.", "Test Result", MB_OK);
//        }
//    }
//};
//
//class GeneratorSquareTest {
//public:
//    static void testSquareWave() {
//        auto base = std::make_unique<GeneratorBase>(0.0);
//        GeneratorSquare squareGen(std::move(base), 1.0, 10); // square wave with 10 duration
//
//        double result = squareGen.simulate();
//        double expected = 1.0;
//
//        // We check the first half period
//        if (std::abs(result - expected) < 1e-6) {
//            MessageBoxA(NULL, "GeneratorSquare test passed.", "Test Result", MB_OK);
//        }
//        else {
//            MessageBoxA(NULL, "GeneratorSquare test failed.", "Test Result", MB_OK);
//        }
//    }
//};
//
//// WinMain function to run the tests
//int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
//    GeneratorBaseTest::testConstantValue();
//    GeneratorNoiseTest::testNoise();
//    GeneratorSineTest::testSineWave();
//    GeneratorSquareTest::testSquareWave();
//
//    return 0;
//}

//#include <windows.h>
//#include <iostream>
//#include <sstream>
//#include <cmath>
//#include <memory>
//#include <string>
//#include "Generator.h"
//
// Define M_PI if not already defined
//#ifndef M_PI
//#define M_PI 3.14159265358979323846
//#endif
//
// Tolerance for floating-point comparison
//constexpr double TOLERANCE = 1e-5;
//
// Function for comparing floating-point numbers with tolerance
//bool areEqual(double a, double b, double tolerance = TOLERANCE) {
//    return std::fabs(a - b) <= tolerance;
//}
//
//
//std::string testCompositeGenerator() {
// 
//    double constantValue = 5.0;
//    double sineAmplitude1 = 2.0, sineOmega1 = M_PI / 4; 
//    double sineAmplitude2 = 1.5, sineOmega2 = M_PI / 6; 
//    double noiseStdDev = 0.5;                           
//    double squareAmplitude1 = 3.0, squareDuration1 = 8; 
//    double squareAmplitude2 = 2.0, squareDuration2 = 4; 
//
//   
//    std::unique_ptr<Generator> generator = std::make_unique<GeneratorSquare>(
//    std::make_unique<GeneratorSquare>(
//    std::make_unique<GeneratorSine>(
//    std::make_unique<GeneratorSine>(
//    std::make_unique<GeneratorNoise>(
//    std::make_unique<GeneratorBase>(constantValue),
//                        noiseStdDev),
//    sineAmplitude1, sineOmega1),
//    sineAmplitude2, sineOmega2),
//    squareAmplitude1, squareDuration1),
//    squareAmplitude2, squareDuration2);
//
//    
//    const int testSteps = 16; 
//    std::ostringstream output;
//    for (int step = 0; step < testSteps; ++step) {
//        
//        double sine1 = sineAmplitude1 * std::sin(sineOmega1 * step);
//        double sine2 = sineAmplitude2 * std::sin(sineOmega2 * step);
//        double square1 = (step % int(squareDuration1) < squareDuration1 / 2) ? squareAmplitude1 : 0.0;
//        double square2 = (step % int(squareDuration2) < squareDuration2 / 2) ? squareAmplitude2 : 0.0;
//        double expectedValue = constantValue + sine1 + sine2 + square1 + square2;
//
//        
//        double simulatedValue = generator->simulate();
//        if (!areEqual(simulatedValue, expectedValue)) {
//            output << "Test failed at step " << step
//                << ": expected " << expectedValue
//                << ", got " << simulatedValue << '\n';
//            return output.str();
//        }
//    }
//
//   
//    output << "All tests passed! OK!" << std::endl;
//    return output.str();
//}
//
//
//int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
//    std::string result = testCompositeGenerator();
//
//   
//    MessageBoxA(nullptr, result.c_str(), "Test Results", MB_OK | MB_ICONINFORMATION);
//
//    return 0;
//}

