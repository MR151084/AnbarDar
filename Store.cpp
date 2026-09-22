#include "Store.hpp"
using namespace std;

int Store::getNumId(string id){
    try {
        return stoi(id.substr(1));
    }
    catch (...) {
        return 0;
    }
}

bool Store::shipmentExists(string id){
    return find_if(all_shipments.begin(), all_shipments.end(),
        [&id](shared_ptr<Shipment>& s){return s->getId() == id;}) != all_shipments.end();
}

shared_ptr<Bin> Store::findBestBin(shared_ptr<Shipment> s){

    shared_ptr<Bin> best = nullptr;
    for (auto& b : bins){
        if (! b->canReceive(s))
            continue;
        
        if (best == nullptr)
            best = b;

        else {
            
            if (b->getType() == BIN_TYPE::dedicated && best->getType() != BIN_TYPE::dedicated)
                best = b;
            else if (best->getType() == BIN_TYPE::dedicated && b->getType() != BIN_TYPE::dedicated)
                continue;
            else if (getNumId(best->getId()) > getNumId(b->getId()))
                best = b;
        }
    }
    return best;
}

void Store::createBin(string bin_id, double capacity, string bin_type){
    if (find_if(bins.begin(), bins.end(), [&bin_id](auto& b){return b->getId() == bin_id;}) != bins.end()){
        cout << "Error: A bin with this ID already exists\n";
        return;
    }
    if (bin_type != BIN_TYPE::standard && bin_type != BIN_TYPE::dedicated && bin_type != BIN_TYPE::cold_storage){
        cout << "Error: Invalid bin type\n";
        return;
    }
    if (capacity <= 0){
        cout << "Error: Invalid capacity\n";
        return;
    }
    bins.push_back(make_shared<Bin>(bin_id, capacity, bin_type));
    cout << "Success: Storage bin " << bin_id << " created successfully\n";
    return;
}

void Store::processQueue(){
    auto wit = waiting.begin();
    while (wit != waiting.end()){
        auto s = *wit;
        auto best = findBestBin(s);
        if (best != nullptr) {
            best->addShipment(s);
            wit = waiting.erase(wit);
        }
        else
            wit++;
    }
}

void Store::receive(istringstream& iss){
    string shipment_id, delivery_type, bin_id, product_name, category;
    double quantity, freshness, decay_rate;
    iss >> shipment_id >> delivery_type;
    if (delivery_type == DELIVERY_TYPE::direct){
        iss >> bin_id;
    }
    iss >> product_name >> category >> quantity >> freshness >> decay_rate;
    
    if (shipmentExists(shipment_id)){
        cout << "Error: A shipment with this ID already exists\n";
        return;
    }
    if (category != CATEGORY::regular && category != CATEGORY::organic && category != CATEGORY::greenhouse){
        cout << "Error: Invalid product category\n";
        return;
    }
    if (freshness < 1 || freshness > 100 || decay_rate <= 0 || quantity <= 0){
        cout << "Error: Invalid shipment parameters\n";
        return;
    }
    shared_ptr<Shipment> s = make_shared<Shipment>(shipment_id, delivery_type, product_name, category,
                                                    quantity, freshness, decay_rate);

    if (delivery_type == DELIVERY_TYPE::direct){
        receiveDirect(s, bin_id);
    }
    else {
        receiveBulk(s);
    }
}

void Store::receiveBulk(shared_ptr<Shipment> s){
    all_shipments.push_back(s);
    auto best = findBestBin(s);
    if (best != nullptr){
        best->addShipment(s);
        cout << "Success: Shipment " << s->getId() << " stored in bin " << best->getId() << "\n";
    }
    else {
        waiting.push_back(s);
        cout << "Success: Shipment " << s->getId() << " added to waiting queue\n";
    }
}

void Store::receiveDirect(shared_ptr<Shipment> s, string bin_id){
    auto it = find_if(bins.begin(), bins.end(), [&bin_id](auto& b){return b->getId() == bin_id;});
    if (it == bins.end()){
        cout << "Error: Bin " << bin_id << " does not exist\n";
        return;
    }

    auto bin = *it;

    if (bin->getRemainingCapacity() < s->getQuantity()){
        cout << "Error: Bin capacity exceeded\n";
        return;
    }
    
    auto shipments = bin->getShipments();
    if (bin->getType() == BIN_TYPE::dedicated && (!shipments.empty())){
        if (shipments[0]->getProductName() != s->getProductName()) {
            cout << "Error: Incompatible product type for dedicated bin\n";
            return;
        }
    }

    bin->addShipment(s);
    all_shipments.push_back(s);
    cout << "Success: Shipment " << s->getId() << " stored in bin " << bin_id << "\n";
    return;
}

void Store::tick(int units){
    if (units < 0){
        cout << "Error: Invalid time units\n";
        return;
    }
    for (int u = 0; u < units; u++){
        for_each(bins.begin(), bins.end(), [](shared_ptr<Bin>& b){b->tick();});
        auto wit = waiting.begin();
        while (wit != waiting.end()){
            (*wit)->decayInQueue();
            if ((*wit)->isSpoiled()) {
                wit = waiting.erase(wit);
            }
            else
                wit++;
        }
        processQueue();
    }

    cout << "Success: Time advanced by " << units << " units\n";
}

void Store::checkSpoilage(){
    bool found = false;
    sort(bins.begin(), bins.end(), [this](shared_ptr<Bin>& a, shared_ptr<Bin>& b)
        {return getNumId(a->getId()) < getNumId(b->getId());});

    ostringstream oss;
    for (auto& b : bins){
        auto spoiled = b->removeSpoiled();
        if (!spoiled.empty()) {
            found = true;
            for (auto& s : spoiled) {
                oss << "- Bin " << b->getId() << ": Shipment " << s->getId()
                    << " (" << s->getProductName() << ", " << s->getQuantity() << " units)\n";
            }
        }
    }

    if (!found) {
        cout << "No spoiled product found.\n";
    }
    else {
        cout << "Spoiled shipments removed:\n";
        cout << oss.str();
    }

}