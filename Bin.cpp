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

bool Bin::canReceive(shared_ptr<Shipment>& s) {
    if (getRemainingCapacity() < s->getQuantity())
        return false;
    
    if (type == BIN_TYPE::dedicated && (! shipments.empty())){
        if (shipments[0]->getProductName() != s->getProductName())
            return false;
    }

    if (s->getCategory() == CATEGORY::organic && type == BIN_TYPE::standard)
        return false;

    for (auto& in : shipments) {
        if ((in->getCategory() == CATEGORY::greenhouse && s->getCategory() == CATEGORY::regular) ||
            (in->getCategory() == CATEGORY::regular && s->getCategory() == CATEGORY::greenhouse)){
            
            return false;
        }
    }

    return true;
}

void Bin::addShipment(shared_ptr<Shipment> s) {shipments.push_back(s);}

void Bin::tick() {
    for (auto& s : shipments){
        s->decayInBin(getModifier());
    }
}

vector<shared_ptr<Shipment>> Bin::removeSpoiled(){
    vector<shared_ptr<Shipment>> spoiled;
    auto it = shipments.begin();
    while (it != shipments.end()){

        if ((*it)->isSpoiled()){
            spoiled.push_back(*it);
            it = shipments.erase(it);
        }
        else {
            it++;
        }   
    }
    return spoiled;
}