#include "Shipment.hpp"

#include <algorithm>

namespace {

const double kMinFreshness = 1.0;
const double kMaxFreshness = 100.0;
const double kQueueDecayFactor = 2.0;
const double kOrganicFreshnessThreshold = 50.0;
const double kOrganicLowFreshnessFactor = 2.0;

}  // namespace

bool isValidCategory(const std::string& category) {
    return category == product_category::kRegular || category == product_category::kOrganic ||
           category == product_category::kGreenhouse;
}

Shipment::Shipment(const std::string& id, const std::string& type, const std::string& product_name,
                   const std::string& category, double quantity, double freshness,
                   double base_decay_rate)
    : id_(id),
      delivery_type_(type),
      product_name_(product_name),
      category_(category),
      quantity_(quantity),
      freshness_(freshness),
      base_decay_rate_(base_decay_rate) {}

const std::string& Shipment::getId() const { return id_; }
const std::string& Shipment::getDeliveryType() const { return delivery_type_; }
const std::string& Shipment::getProductName() const { return product_name_; }
const std::string& Shipment::getCategory() const { return category_; }
double Shipment::getQuantity() const { return quantity_; }
double Shipment::getFreshness() const { return freshness_; }
double Shipment::getBaseDecayRate() const { return base_decay_rate_; }

bool Shipment::hasValidParameters() const {
    return quantity_ > 0 && base_decay_rate_ > 0 && freshness_ >= kMinFreshness &&
           freshness_ <= kMaxFreshness;
}

bool Shipment::isSpoiled() const { return freshness_ <= 0; }

void Shipment::decayInQueue() {
    freshness_ = std::max(freshness_ - kQueueDecayFactor * base_decay_rate_, 0.0);
}

void Shipment::decayInBin(double bin_modifier) {
    double rate = base_decay_rate_;

    if (category_ == product_category::kRegular) {
        rate = base_decay_rate_ * bin_modifier;
    } else if (category_ == product_category::kOrganic) {
        rate = base_decay_rate_ * bin_modifier;
        if (freshness_ <= kOrganicFreshnessThreshold) {
            rate = rate * kOrganicLowFreshnessFactor;
        }
    }

    freshness_ = std::max(freshness_ - rate, 0.0);
}
