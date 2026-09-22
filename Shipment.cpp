#include "Shipment.hpp"
using namespace std;

Shipment::Shipment(string id, string dt, string p_name,
    string cat, double qty, double fresh, double decay) : id(id), delivery_type(dt),
    product_name(p_name), category(cat), quantity(qty), freshness(fresh), base_decay_rate(decay) {}

string Shipment::getId() {return id;}
string Shipment::getDeliveryType() {return delivery_type;}
string Shipment::getProductName() {return product_name;}
string Shipment::getCategory() {return category;}
double Shipment::getQuantity() {return quantity;}
double Shipment::getFreshness() {return freshness;}
double Shipment::getBaseDecayRate() {return base_decay_rate;}

bool Shipment::isSpoiled() {return freshness <= 0;}

void Shipment::decayInQueue() {
    freshness = max(freshness - 2.0 * base_decay_rate, 0.0);
}

void Shipment::decayInBin(double bin_modifier) {
    if (isSpoiled())
        return;
    
    double rate;

    if (category == CATEGORY::regular) {
        rate = base_decay_rate * bin_modifier;
    }
    else if (category == CATEGORY::organic) {
        rate = base_decay_rate * bin_modifier;
        rate = freshness > 50 ? rate : 2 * rate;
    }
    else {
        rate = base_decay_rate;
    }
    
    freshness = max(freshness - rate, 0.0);
}