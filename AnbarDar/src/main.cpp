#include <iostream>
#include <sstream>
#include <string>

#include "Store.hpp"

namespace {

const std::string kCreateBinCommand = "create_bin";
const std::string kReceiveShipmentCommand = "receive_shipment";
const std::string kTickCommand = "tick";
const std::string kCheckSpoilageCommand = "check_spoilage";

void handleCreateBin(std::istringstream& input, Store& store) {
    std::string bin_id;
    std::string type;
    double capacity = 0.0;
    input >> bin_id >> capacity >> type;

    store.createBin(bin_id, capacity, type);
}

void handleReceiveShipment(std::istringstream& input, Store& store) {
    std::string shipment_id;
    std::string type;
    std::string bin_id;
    std::string product_name;
    std::string category;
    double quantity = 0.0;
    double freshness = 0.0;
    double decay_rate = 0.0;

    input >> shipment_id >> type;
    if (type == delivery_type::kDirect) {
        input >> bin_id;
    }
    input >> product_name >> category >> quantity >> freshness >> decay_rate;

    ShipmentPtr shipment = std::make_shared<Shipment>(shipment_id, type, product_name, category,
                                                      quantity, freshness, decay_rate);
    store.receiveShipment(shipment, bin_id);
}

void handleTick(std::istringstream& input, Store& store) {
    int units = 0;
    input >> units;

    store.tick(units);
}

}  // namespace

int main() {
    Store store;
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;

        if (command == kCreateBinCommand) {
            handleCreateBin(input, store);
        } else if (command == kReceiveShipmentCommand) {
            handleReceiveShipment(input, store);
        } else if (command == kTickCommand) {
            handleTick(input, store);
        } else if (command == kCheckSpoilageCommand) {
            store.checkSpoilage();
        }
    }

    return 0;
}
