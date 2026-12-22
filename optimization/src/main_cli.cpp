#include "OptimizationApp.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
    void usage(std::ostream& out, const char* program) {
        out << "Usage: " << program << " <rosenbrock|sphere|linear> <gradient|random> X Y [options]\n"
            << "  --bounds XMIN XMAX YMIN YMAX   --coeff A B (linear: A*x + B*y)\n"
            << "  --stop <iterations N | ftol F | xtol X>   (repeatable; replaces defaults)\n"
            << "  gradient: --step MAX   --precision EPS   --h H\n"
            << "  random:   --probability P   --radius R   --seed N\n";
    }

    Settings parse(int argc, char* argv[]) {
        Settings s;
        const std::string function = argv[1], method = argv[2];
        if (function == "sphere") s.objective = Objective::Sphere;
        else if (function == "linear") s.objective = Objective::Linear;
        else if (function != "rosenbrock") throw std::invalid_argument("Unknown function: " + function);
        if (method == "random") s.method = Method::Random;
        else if (method != "gradient") throw std::invalid_argument("Unknown method: " + method);

        int i = 3;
        auto read = [&](auto& value) {
            if (i == argc) throw std::invalid_argument("Missing numeric argument.");
            std::istringstream input(argv[i++]);
            if (!(input >> value) || !input.eof() || !std::isfinite(value))
                throw std::invalid_argument(std::string("Invalid number: ") + argv[i - 1]);
        };
        read(s.start[0]);
        read(s.start[1]);

        bool stopGiven = false;
        while (i < argc) {
            const std::string option = argv[i++];
            if (option == "--bounds") {
                read(s.lower[0]); read(s.upper[0]);
                read(s.lower[1]); read(s.upper[1]);
            }
            else if (option == "--coeff" && s.objective == Objective::Linear) {
                read(s.coefficients[0]); read(s.coefficients[1]);
            }
            else if (option == "--stop") {
                if (!stopGiven) {
                    s.iterations = 0;
                    s.fTolerance = 0;
                    s.xTolerance = 0;
                    s.criteria.clear();
                    stopGiven = true;
                }
                if (i == argc) throw std::invalid_argument("Missing --stop type.");
                const std::string type = argv[i++];
                double value = 0;
                read(value);
                if (type == "iterations") {
                    if (value < 1 || std::floor(value) != value)
                        throw std::invalid_argument("iterations must be a positive integer");
                    s.criteria.push_back(std::make_shared<MaxIterations>(static_cast<int>(value)));
                }
                else if (type == "ftol") {
                    if (value <= 0) throw std::invalid_argument("ftol must be positive");
                    s.criteria.push_back(std::make_shared<FunctionTolerance>(value));
                }
                else if (type == "xtol") {
                    if (value <= 0) throw std::invalid_argument("xtol must be positive");
                    s.criteria.push_back(std::make_shared<StepTolerance>(value));
                }
                else {
                    throw std::invalid_argument("Unknown --stop type: " + type);
                }
            }
            else if (method == "gradient" && option == "--step") read(s.maxStep);
            else if (method == "gradient" && option == "--precision") read(s.precision);
            else if (method == "gradient" && option == "--h") read(s.h);
            else if (method == "random" && option == "--probability") read(s.probability);
            else if (method == "random" && option == "--radius") read(s.radius);
            else if (method == "random" && option == "--seed") read(s.seed);
            else throw std::invalid_argument("Unknown or inapplicable option: " + option);
        }
        return s;
    }
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        usage(std::cout, argv[0]);
        return 0;
    }
    if (argc < 5) {
        usage(std::cerr, argv[0]);
        return 1;
    }
    try {
        const Settings settings = parse(argc, argv);
        const auto function = settings.makeFunction();
        const auto result = runOptimization(settings, *function);
        std::cout << std::setprecision(12)
                  << "x = (" << result.x[0] << ", " << result.x[1] << ")\n"
                  << "f = " << result.f << "\nIterations: " << result.iters
                  << "\nStop: " << result.reason << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
