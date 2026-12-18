#include "../include/CLI11.hpp"
#include <iostream>
#include <numeric>
#include <vector>

int main(int argc, char** argv) {
    CLI::App app;
    app.require_subcommand(1);

    std::vector<double> numbers;
    auto add = app.add_subcommand("add", "Sum numbers");
    add->add_option("numbers", numbers, "Numbers to add")->required()->type_name("NUMBERS");

    auto subtract = app.add_subcommand("sub", "Subtract numbers");
    double minuend, subtrahend;
    subtract->add_option("minuend", minuend, "Minuend")->required()->type_name("MINUEND");
    subtract->add_option("subtrahend", subtrahend, "Subtrahend")->required()->type_name("SUBTRAHEND");

    CLI11_PARSE(app, argc, argv);

    if(add->parsed()) {
        double sum = std::accumulate(numbers.begin(), numbers.end(), 0.0);
        std::cout << "Sum: " << sum << std::endl;
    }

    if(subtract->parsed()) {
        double difference = minuend - subtrahend;
        std::cout << "Difference: " << difference << std::endl;
    }

    return 0;
}