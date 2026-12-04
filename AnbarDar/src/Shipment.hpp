#pragma once

#include <memory>
#include <string>

namespace delivery_type {
const std::string kDirect = "DIRECT";
}

namespace product_category {
const std::string kRegular = "regular";
const std::string kOrganic = "organic";
const std::string kGreenhouse = "greenhouse";
}

bool isValidCategory(const std::string& category);

class Shipment {
public:
    Shipment(const std::string& id, const std::string& type, const std::string& product_name,
             const std::string& category, double quantity, double freshness,
             double base_decay_rate);

    const std::string& getId() const;
    const std::string& getDeliveryType() const;
    const std::string& getProductName() const;
    const std::string& getCategory() const;
    double getQuantity() const;
    double getFreshness() const;
    double getBaseDecayRate() const;

    bool hasValidParameters() const;
    bool isSpoiled() const;
    void decayInBin(double bin_modifier);
    void decayInQueue();

private:
    std::string id_;
    std::string delivery_type_;
    std::string product_name_;
    std::string category_;
    double quantity_;
    double freshness_;
    double base_decay_rate_;
};

using ShipmentPtr = std::shared_ptr<Shipment>;
