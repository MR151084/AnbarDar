#include "Bin.hpp"
using namespace std;

Bin::Bin(string id, double cap, string type) : id(id), capacity(cap), type(type) {}

string Bin::getId() {return id;}
double Bin::getCapacity() {return capacity;}
string Bin::getType() {return type;}
vector<shared_ptr<Shipment>> Bin::getShipments() {return shipments;}

double Bin::getModifier() {
    if (type == BIN_TYPE::standard)
        return 1.0;
    else if (type == BIN_TYPE::cold_storage)
        return 0.5;
    else
        return 0.8;
}

double Bin::getUsedCapacity() {
    double total = 0.0;
    for (auto& s : shipments){
        total += s->getQuantity();
    }
    return total;
}

double Bin::getRemainingCapacity() {return capacity - getUsedCapacity();}