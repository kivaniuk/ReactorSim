#include <iomanip>
#include <iostream>
#include "Reactor.h"
#include <limits>
#include <string_view>

std::string_view stateName(ReactorState state) {
    switch (state) {
    case ReactorState::Normal: return "NORMAL";
    case ReactorState::Warning: return "WARNING";
    case ReactorState::Scrammed: return "SCRAMMED";
    case ReactorState::CoreDamage: return "CORE DAMAGE";
    }
    return "UNKNOWN";
}

void printStatus(const Reactor& reactor) {
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "\n==========REACTOR STATUS==========\n";
    std::cout << "  Reactor State  " << std::setw(11) << stateName(reactor.state()) << "\n";
    std::cout << "  Safety system  " << std::setw(10) << (reactor.safetyOn() ? "ON" : "OFF") << "\n";
    std::cout << "  Rods inserted  " << std::setw(10) << reactor.rods() << " %\n";
    std::cout << "  Power          " << std::setw(10) << reactor.power() << " %\n";
    std::cout << "  Temperature    " << std::setw(10) << reactor.temp() << " C\n";
    std::cout << "  Reactor heat   " << std::setw(10) << reactor.thermalMW() << " MW\n";
    std::cout << "  Electricity    " << std::setw(10) << reactor.electricMW() << " MW\n";
    std::cout << "  Pump           " << std::setw(10) << (reactor.pumpOn() ? "ON" : "OFF") << "\n";
    std::cout << "====================================\n";
}

void printMenu(std::string_view title) {
    std::cout << "\n==========" << title << "==========\n"
        << "1) INSERT rods 5%\n"
        << "2) WITHDRAW rods 5%\n"
        << "3) Wait 10 seconds\n"
        << "4) SCRAM\n"
        << "5) Pump switch ( ON | OFF )\n"
		<< "6) Reset reactor\n"
        << "7) Safety systems switch ( ON | OFF)\n"
        << "8) Explain how the reactor works\n"
        << "9) Quit\n"
        << "====================================\n";
}

void printHelp() {
    std::cout << R"(
========= HOW THE REACTOR WORKS =========
 1. Uranium atoms split and release heat
    and neutrons.
 2. Those neutrons split more atoms. This
    is the chain reaction.
 3. Control rods absorb neutrons:
      rods IN  -> less power
      rods OUT -> more power
 4. Water carries the heat away. It makes
    steam, which spins a turbine and
    produces electricity.
 5. Only about a third of the heat becomes
    electricity. The rest is waste heat.
 6. SCRAM pushes all the rods in to stop
    the chain reaction.

 Power takes time to change. Move the
 rods, then choose Wait to see the effect.
=========================================
)";
}

int main() {
	Reactor reactor;
    bool running = true;
    while (running)
    {
        printStatus(reactor);
        printMenu("Reactor Controls");

        int choice = 0;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            reactor.setRods(reactor.rods() + 5.0);
            break;

        case 2:
            reactor.setRods(reactor.rods() - 5.0);
            break;

        case 3:
            for (int i = 0; i < 10; i++) {
                reactor.update(1.0);
            }
            break;

        case 4:
            reactor.scram();
            break;

        case 5:
            reactor.setPump(!reactor.pumpOn());
            break;

        case 6:
            reactor.reset();
            break;

        case 7:
			reactor.setSafety(!reactor.safetyOn());
			break;

        case 8:
            printHelp();
            break;

        case 9:
            running = false;
            break;

        
        default:
            std::cout << "Please only use numbers from 1 to 9!!!\n";
            break;
        }
    }

	
}