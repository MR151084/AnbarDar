#pragma once

#include <list>
#include <set>
#include <string>
#include <vector>

#include "Bin.hpp"
#include "Shipment.hpp"

class Store {
public:
    void createBin(const std::string& bin_id, double capacity, const std::string& type);
    void receiveShipment(const ShipmentPtr& shipment, const std::string& bin_id);
    void tick(int units);
    void checkSpoilage();

private:
    Bin* findBin(const std::string& bin_id);
    Bin* findBestBin(const ShipmentPtr& shipment);
    void receiveDirect(const ShipmentPtr& shipment, const std::string& bin_id);
    void receiveBulk(const ShipmentPtr& shipment);
    void decayWaitingShipments();
    void processQueue();

    std::vector<Bin> bins_;
    std::list<ShipmentPtr> waiting_;
    std::set<std::string> shipment_ids_;
};
