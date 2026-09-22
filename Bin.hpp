#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>
#include <algorithm>
#include <memory>
#include "Shipment.hpp"
using namespace std;

namespace BIN_TYPE {
    inline string standard = "standard";
    inline string cold_storage = "cold_storage";
    inline string dedicated = "dedicated";
};

class Bin {
    public:
        Bin(string id, double cap, string type);
        string getId();
        double getCapacity();
        string getType();
        double getModifier();
        double getUsedCapacity();
        double getRemainingCapacity();
        vector<shared_ptr<Shipment>> getShipments();
        bool canReceive(shared_ptr<Shipment>& s);
        void addShipment(shared_ptr<Shipment> s);
        void tick();
        vector<shared_ptr<Shipment>> removeSpoiled();
    private:
        string id;
        double capacity;
        string type;
        vector<shared_ptr<Shipment>> shipments;
};