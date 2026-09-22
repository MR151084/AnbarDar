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