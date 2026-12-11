#include "common.hpp"

int main()
{
    SimulationInput input = parse_input();

    for (int i = 0; i < (int)input.policies.size(); i++)
    {
        SimulationResult res = dispatch_algorithm(input, input.policies[i]);
        print_result(res, input.mode);
    }

    return 0;
}