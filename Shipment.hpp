#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>
#include <algorithm>
using namespace std;

namespace DELIVERY_TYPE {
    inline string direct = "DIRECT";
    inline string bulk = "BULK";
};
namespace CATEGORY {
    inline string regular = "regular";
    inline string organic = "organic";
    inline string greenhouse = "greenhouse";
};

class Shipment {
    public:
        Shipment(string id, string dt, string p_name,
            string cat, double qty, double fresh, double decay);

        string getId();
        string getDeliveryType();
        string getProductName();
        string getCategory();
        double getQuantity();
        double getFreshness();
        double getBaseDecayRate();
        bool isSpoiled();
        void decayInBin(double bin_modifier);
        void decayInQueue();

    private:
        string id;
        string delivery_type;
        string product_name;
        double quantity;
        double freshness;
        double base_decay_rate;
        string category;
};