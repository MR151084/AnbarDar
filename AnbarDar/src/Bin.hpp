#pragma once

#include <string>
#include <vector>

#include "Shipment.hpp"

namespace bin_type {
const std::string kStandard = "standard";
const std::string kColdStorage = "cold_storage";
const std::string kDedicated = "dedicated";
}

bool isValidBinType(const std::string& type);

class Bin {
public:
    Bin(const std::string& id, double capacity, const std::string& type);

    const std::string& getId() const;
    double getCapacity() const;
    const std::string& getType() const;
    double getModifier() const;
    double getUsedCapacity() const;
    double getRemainingCapacity() const;
    const std::vector<ShipmentPtr>& getShipments() const;

    bool hasRoomFor(const ShipmentPtr& shipment) const;
    bool acceptsProduct(const ShipmentPtr& shipment) const;
    bool canReceive(const ShipmentPtr& shipment) const;
    void addShipment(const ShipmentPtr& shipment);
    void tick();
    std::vector<ShipmentPtr> removeSpoiled();

private:
    std::string id_;
    double capacity_;
    std::string type_;
    std::vector<ShipmentPtr> shipments_;
};
