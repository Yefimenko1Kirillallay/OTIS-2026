#pragma once

#include "plant.h"
#include "pid.h"

#include <cstddef>
#include <string>
#include <vector>

enum class SimulationMode
{
    FixedSteps,
    UntilTolerance
};

enum class DisturbanceType
{
    Step,
    Impulse,
    Harmonic
};

/** A Task 01/02-style external disturbance profile. */
struct DisturbanceConfig
{
    DisturbanceType type{DisturbanceType::Step};
    double stepValue{};
};

struct SimulationConfig
{
    double setpoint;
    double dt;
    SimulationMode mode;
    std::size_t steps;
    double tolerance;
    std::size_t maxSteps;
    DisturbanceConfig disturbance{};
};

struct Sample
{
    std::size_t step;
    double time;
    double setpoint;
    double output;
    double error;
    double control;
    double disturbance;
};

/** Runs a PID-controlled plant with an additive disturbance profile. */
std::vector<Sample> simulate(
    Plant& plant, PidController& controller, const SimulationConfig& config);

/** Writes simulation samples as a semicolon-separated table. */
bool saveCsv(const std::vector<Sample>& samples, const std::string& path);
