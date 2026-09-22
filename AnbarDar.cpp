#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>
#include <algorithm>
#include "Store.hpp"
using namespace std;
//I read the email on tuesday (last day of deadline). This is a 12 hours work.

namespace COMMANDS {
    inline string create_bin = "create_bin";
    inline string receive_shipment = "receive_shipment";
    inline string tick = "tick";
    inline string check_spoilage = "check_spoilage";
}

int main(){
        Store sys;
    string line;
    while(getline(cin, line)){
        string command;
        istringstream iss(line);
        iss >> command;

        if (command == COMMANDS::create_bin){
            double capacity;
            string bin_id, bin_type;
            iss >> bin_id >> capacity >> bin_type;
            sys.createBin(bin_id, capacity, bin_type);
        }
        else if (command == COMMANDS::receive_shipment){
            sys.receive(iss);
        }
        else if (command == COMMANDS::tick){
            int units;
            iss >> units;
            sys.tick(units);
        }
        else if (command == COMMANDS::check_spoilage){
            sys.checkSpoilage();
        }
    }
    return 0;
}