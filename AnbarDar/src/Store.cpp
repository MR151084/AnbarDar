#include "Store.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace {

int getNumericId(const std::string& id) {
    try {
        return std::stoi(id.substr(1));
    } catch (const std::exception&) {
        return 0;
    }
}

bool isDedicated(const Bin& bin) { return bin.getType() == bin_type::kDedicated; }

bool hasSmallerId(const Bin* first, const Bin* second) {
    return getNumericId(first->getId()) < getNumericId(second->getId());
}

bool isBetterBin(const Bin* candidate, const Bin* current) {
    if (isDedicated(*candidate) != isDedicated(*current)) {
        return isDedicated(*candidate);
    }
    return hasSmallerId(candidate, current);
}

}  // namespace

Bin* Store::findBin(const std::string& bin_id) {
    for (Bin& bin : bins_) {
        if (bin.getId() == bin_id) {
            return &bin;
        }
    }
    return nullptr;
}

Bin* Store::findBestBin(const ShipmentPtr& shipment) {
    Bin* best = nullptr;
    for (Bin& bin : bins_) {
        if (!bin.canReceive(shipment)) {
            continue;
        }
        if (best == nullptr || isBetterBin(&bin, best)) {
            best = &bin;
        }
    }
    return best;
}

void Store::createBin(const std::string& bin_id, double capacity, const std::string& type) {
    if (findBin(bin_id) != nullptr) {
        std::cout << "Error: A bin with this ID already exists\n";
        return;
    }
    if (!isValidBinType(type)) {
        std::cout << "Error: Invalid bin type\n";
        return;
    }
    if (capacity <= 0) {
        std::cout << "Error: Invalid capacity\n";
        return;
    }

    bins_.push_back(Bin(bin_id, capacity, type));
    std::cout << "Success: Storage bin " << bin_id << " created successfully\n";
}

void Store::receiveShipment(const ShipmentPtr& shipment, const std::string& bin_id) {
    if (shipment_ids_.count(shipment->getId()) > 0) {
        std::cout << "Error: A shipment with this ID already exists\n";
        return;
    }
    if (!isValidCategory(shipment->getCategory())) {
        std::cout << "Error: Invalid product category\n";
        return;
    }
    if (!shipment->hasValidParameters()) {
        std::cout << "Error: Invalid shipment parameters\n";
        return;
    }

    if (shipment->getDeliveryType() == delivery_type::kDirect) {
        receiveDirect(shipment, bin_id);
    } else {
        receiveBulk(shipment);
    }
}

void Store::receiveDirect(const ShipmentPtr& shipment, const std::string& bin_id) {
    Bin* bin = findBin(bin_id);
    if (bin == nullptr) {
        std::cout << "Error: Bin " << bin_id << " does not exist\n";
        return;
    }
    if (!bin->hasRoomFor(shipment)) {
        std::cout << "Error: Bin capacity exceeded\n";
        return;
    }
    if (!bin->acceptsProduct(shipment)) {
        std::cout << "Error: Incompatible product type for dedicated bin\n";
        return;
    }

    bin->addShipment(shipment);
    shipment_ids_.insert(shipment->getId());
    std::cout << "Success: Shipment " << shipment->getId() << " stored in bin " << bin_id << "\n";
}

void Store::receiveBulk(const ShipmentPtr& shipment) {
    shipment_ids_.insert(shipment->getId());

    Bin* best = findBestBin(shipment);
    if (best != nullptr) {
        best->addShipment(shipment);
        std::cout << "Success: Shipment " << shipment->getId() << " stored in bin " << best->getId()
                  << "\n";
    } else {
        waiting_.push_back(shipment);
        std::cout << "Success: Shipment " << shipment->getId() << " added to waiting queue\n";
    }
}

void Store::decayWaitingShipments() {
    auto it = waiting_.begin();
    while (it != waiting_.end()) {
        (*it)->decayInQueue();
        if ((*it)->isSpoiled()) {
            it = waiting_.erase(it);
        } else {
            ++it;
        }
    }
}

void Store::processQueue() {
    auto it = waiting_.begin();
    while (it != waiting_.end()) {
        Bin* best = findBestBin(*it);
        if (best != nullptr) {
            best->addShipment(*it);
            it = waiting_.erase(it);
        } else {
            ++it;
        }
    }
}

void Store::tick(int units) {
    if (units < 0) {
        std::cout << "Error: Invalid time units\n";
        return;
    }

    for (int unit = 0; unit < units; unit++) {
        for (Bin& bin : bins_) {
            bin.tick();
        }
        decayWaitingShipments();
        processQueue();
    }

    std::cout << "Success: Time advanced by " << units << " units\n";
}

void Store::checkSpoilage() {
    std::vector<Bin*> sorted_bins;
    for (Bin& bin : bins_) {
        sorted_bins.push_back(&bin);
    }
    std::stable_sort(sorted_bins.begin(), sorted_bins.end(), hasSmallerId);

    std::ostringstream report;
    for (Bin* bin : sorted_bins) {
        for (const ShipmentPtr& shipment : bin->removeSpoiled()) {
            report << "- Bin " << bin->getId() << ": Shipment " << shipment->getId() << " ("
                   << shipment->getProductName() << ", " << shipment->getQuantity() << " units)\n";
        }
    }

    if (report.str().empty()) {
        std::cout << "No spoiled product found.\n";
    } else {
        std::cout << "Spoiled shipments removed:\n" << report.str();
    }
}
