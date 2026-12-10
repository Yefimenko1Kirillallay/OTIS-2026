#include "simulation.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace
{
double disturbanceAt(std::size_t step, const DisturbanceConfig& config)
{
    switch (config.type)
    {
    case DisturbanceType::Step:
        return config.stepValue;
    case DisturbanceType::Impulse:
        return step == 0 ? 1.0 : 0.0;
    case DisturbanceType::Harmonic:
        return std::sin(static_cast<double>(step));
    }
    throw std::invalid_argument("Unknown disturbance type.");
}
}

std::vector<Sample> simulate(
    Plant& plant, PidController& controller, const SimulationConfig& config)
{
    if (config.dt <= 0.0 || config.tolerance < 0.0)
    {
        throw std::invalid_argument("Invalid simulation parameters.");
    }
    if (config.mode == SimulationMode::UntilTolerance
    && config.maxSteps == 0)
    {
    throw std::invalid_argument("Maximum steps must be positive.");
    }
    if (config.mode == SimulationMode::FixedSteps && config.steps == 0)
    {
        throw std::invalid_argument("The number of steps must be positive.");
    }

    controller.reset();
    std::vector<Sample> samples;
    const std::size_t limit = config.mode == SimulationMode::FixedSteps
        ? config.steps
        : config.maxSteps;

    for (std::size_t step = 0; step < limit; ++step)
    {
        const double currentOutput = plant.output();
        const double error = config.setpoint - currentOutput;
        if (config.mode == SimulationMode::UntilTolerance
            && step > 0 && std::abs(error) <= config.tolerance)
        {
            break;
        }

        const double control = controller.update(config.setpoint, currentOutput);
        const double disturbance = disturbanceAt(step, config.disturbance);
        const double output = plant.step(control, disturbance);
        samples.push_back({
            step + 1,
            static_cast<double>(step + 1) * config.dt,
            config.setpoint,
            output,
            config.setpoint - output,
            control,
            disturbance
        });

        if (config.mode == SimulationMode::UntilTolerance
            && std::abs(samples.back().error) <= config.tolerance)
        {
            break;
        }
    }

    return samples;
}

bool saveCsv(const std::vector<Sample>& samples, const std::string& path)
{
    std::ofstream file(path);
    if (!file)
    {
        return false;
    }

    file << "step;time;setpoint;output;error;control;disturbance\n";
    file << std::fixed << std::setprecision(6);
    for (const auto& sample : samples)
    {
        file << sample.step << ';' << sample.time << ';'
             << sample.setpoint << ';' << sample.output << ';'
             << sample.error << ';' << sample.control << ';'
             << sample.disturbance << '\n';
    }
    return static_cast<bool>(file);
}
