#include "Bin.hpp"

namespace {

const double kStandardModifier = 1.0;
const double kColdStorageModifier = 0.5;
const double kDedicatedModifier = 0.8;

bool areIncompatibleCategories(const std::string& first, const std::string& second) {
    return (first == product_category::kGreenhouse && second == product_category::kRegular) ||
           (first == product_category::kRegular && second == product_category::kGreenhouse);
}

}  // namespace

bool isValidBinType(const std::string& type) {
    return type == bin_type::kStandard || type == bin_type::kColdStorage ||
           type == bin_type::kDedicated;
}

Bin::Bin(const std::string& id, double capacity, const std::string& type)
    : id_(id), capacity_(capacity), type_(type) {}

const std::string& Bin::getId() const { return id_; }
double Bin::getCapacity() const { return capacity_; }
const std::string& Bin::getType() const { return type_; }
const std::vector<ShipmentPtr>& Bin::getShipments() const { return shipments_; }

double Bin::getModifier() const {
    if (type_ == bin_type::kStandard) {
        return kStandardModifier;
    }
    if (type_ == bin_type::kColdStorage) {
        return kColdStorageModifier;
    }
    return kDedicatedModifier;
}

double Bin::getUsedCapacity() const {
    double total = 0.0;
    for (const ShipmentPtr& shipment : shipments_) {
        total += shipment->getQuantity();
    }
    return total;
}

double Bin::getRemainingCapacity() const { return capacity_ - getUsedCapacity(); }

bool Bin::hasRoomFor(const ShipmentPtr& shipment) const {
    return getRemainingCapacity() >= shipment->getQuantity();
}

bool Bin::acceptsProduct(const ShipmentPtr& shipment) const {
    if (type_ != bin_type::kDedicated || shipments_.empty()) {
        return true;
    }
    return shipments_[0]->getProductName() == shipment->getProductName();
}

bool Bin::canReceive(const ShipmentPtr& shipment) const {
    if (!hasRoomFor(shipment) || !acceptsProduct(shipment)) {
        return false;
    }

    if (shipment->getCategory() == product_category::kOrganic && type_ == bin_type::kStandard) {
        return false;
    }

    for (const ShipmentPtr& stored : shipments_) {
        if (areIncompatibleCategories(stored->getCategory(), shipment->getCategory())) {
            return false;
        }
    }

    return true;
}

void Bin::addShipment(const ShipmentPtr& shipment) { shipments_.push_back(shipment); }

void Bin::tick() {
    for (const ShipmentPtr& shipment : shipments_) {
        shipment->decayInBin(getModifier());
    }
}

std::vector<ShipmentPtr> Bin::removeSpoiled() {
    std::vector<ShipmentPtr> spoiled;
    std::vector<ShipmentPtr> remaining;

    for (const ShipmentPtr& shipment : shipments_) {
        if (shipment->isSpoiled()) {
            spoiled.push_back(shipment);
        } else {
            remaining.push_back(shipment);
        }
    }

    shipments_ = remaining;
    return spoiled;
}
