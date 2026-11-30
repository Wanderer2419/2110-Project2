#include "HashTable.h"
#include <iostream>
#include <cctype>
#include <iomanip>

// Remove whitespace from beginning and end
static std::string trimText(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n\f\v");

    if (start == std::string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n\f\v");

    return text.substr(start, end - start + 1);
}

// Normalize text for case-insensitive comparison
static std::string normalizeText(std::string text) {
    text = trimText(text);

    for (char& ch : text) {
        ch = static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch))
        );
    }

    return text;
}

// Normalize facility ID
std::string normalizeIDhash(std::string id) {
    id = trimText(id);

    for (char& ch : id) {
        ch = static_cast<char>(
            std::toupper(static_cast<unsigned char>(ch))
        );
    }

    return id;
}

// Validate facility ID
bool isValidID(const std::string& id) {
    if (id.length() != 4 || id[0] != 'F') {
        return false;
    }

    for (int i = 1; i < 4; i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }

    return true;
}

// Constructor: Initialize hash table and counters
HashTable::HashTable(size_t capacity)
    : table(capacity == 0 ? 101 : capacity),
      count(0),
      collisions(0) {}

// Hash function: Convert facility ID into bucket index
size_t HashTable::hashFunction(const std::string& id) const {
    size_t hash = 0;

    for (char ch : id) {
        hash = (hash * 31 + static_cast<unsigned char>(ch))
               % table.size();
    }

    return hash;
}

// Insert a facility into the hash table
bool HashTable::insert(const Facility& facility) {

    // Normalize and validate facility ID
    std::string id = normalizeIDhash(facility.getID());

    if (!isValidID(id)) {
        return false;
    }

    // Calculate bucket index
    size_t index = hashFunction(id);

    // Check for duplicate facility IDs
    for (const Facility& existing : table[index]) {
        if (existing.getID() == id) {
            return false;
        }
    }

    // Trim facility fields
    std::string name = trimText(facility.getName());
    std::string building = trimText(facility.getBuilding());
    std::string category = trimText(facility.getCategory());

    // Reject empty required fields
    if (name.empty() || building.empty() || category.empty()) {
        return false;
    }

    // Preserve first accepted category spelling
    for (const Facility& existing : facilities) {
        if (normalizeText(existing.getCategory()) ==
            normalizeText(category)) {

            category = existing.getCategory();
            break;
        }
    }

    // Create normalized facility
    Facility normalizedFacility(
        id,
        name,
        building,
        category
    );

    // Count collision if bucket is not empty
    if (!table[index].empty()) {
        collisions++;
    }

    // Insert into hash table
    table[index].push_back(normalizedFacility);

    // FINAL: Maintain original file order
    facilities.push_back(normalizedFacility);

    // Increase facility count
    count++;

    return true;
}

// Search for a facility using its ID
const Facility* HashTable::searchByID(
    const std::string& id
) const {

    std::string normalizedID = normalizeIDhash(id);

    if (!isValidID(normalizedID)) {
        return nullptr;
    }

    size_t index = hashFunction(normalizedID);

    for (const Facility& facility : table[index]) {
        if (facility.getID() == normalizedID) {
            return &facility;
        }
    }

    return nullptr;
}

// Search facilities by complete name
void HashTable::searchByName(
    const std::string& name
) const {

    std::string normalizedName = normalizeText(name);

    // Validate input
    if (normalizedName.empty()) {
        std::cout << "Error: Facility name cannot be empty.\n";
        return;
    }

    size_t matches = 0;

    // Search in original file order
    for (const Facility& facility : facilities) {

        if (normalizeText(facility.getName()) ==
            normalizedName) {

            facility.display();
            std::cout << "--------------------\n";

            matches++;
        }
    }

    // Handle unsuccessful search
    if (matches == 0) {
        std::cout << "No facilities found with name: "
                  << trimText(name) << "\n";
    }

    std::cout << "Matches: " << matches << "\n";
}

// Search facilities by complete category
void HashTable::searchByCategory(
    const std::string& category
) const {

    std::string normalizedCategory = normalizeText(category);

    // Validate input
    if (normalizedCategory.empty()) {
        std::cout << "Error: Category cannot be empty.\n";
        return;
    }

    size_t matches = 0;

    // Search in original file order
    for (const Facility& facility : facilities) {

        if (normalizeText(facility.getCategory()) ==
            normalizedCategory) {

            facility.display();
            std::cout << "--------------------\n";

            matches++;
        }
    }

    // Handle unsuccessful search
    if (matches == 0) {
        std::cout << "No facilities found in category: "
                  << trimText(category) << "\n";
    }

    std::cout << "Matches: " << matches << "\n";
}

// Return number of stored facilities
size_t HashTable::size() const {
    return count;
}

// Return number of collisions
size_t HashTable::collisionCount() const {
    return collisions;
}

// Return hash table capacity
size_t HashTable::capacity() const {
    return table.size();
}

// Display all facilities in original file order
void HashTable::displayAll() const {

    if (facilities.empty()) {
        std::cout << "No facilities available.\n";
        std::cout << "Total facilities: 0\n";
        return;
    }

    for (const Facility& facility : facilities) {
        facility.display();
        std::cout << "--------------------\n";
    }

    std::cout << "Total facilities: " << count << "\n";
}

// Generate facility category report
void HashTable::generateCategoryReport() const {

    std::cout << "\n===== Facility Category Report =====\n";

    // Handle empty data
    if (facilities.empty()) {
        std::cout << "No facilities available.\n";
        std::cout << "Total facilities: 0\n";
        return;
    }

    // Structure to store category and count
    struct CategoryStats {
        std::string category;
        size_t count;
    };

    // Store distinct categories
    std::vector<CategoryStats> categories;

    // Count facilities in each category
    for (const Facility& facility : facilities) {

        std::string category = facility.getCategory();
        bool found = false;

        // Check if category already exists
        for (CategoryStats& existing : categories) {

            if (normalizeText(existing.category) ==
                normalizeText(category)) {

                existing.count++;
                found = true;
                break;
            }
        }

        // Add new category
        if (!found) {
            categories.push_back({category, 1});
        }
    }

    // Save original output formatting
    auto oldFlags = std::cout.flags();
    auto oldPrecision = std::cout.precision();

    // Display report header
    std::cout << std::left
              << std::setw(30) << "Category"
              << std::setw(10) << "Count"
              << "Percentage\n";

    std::cout << std::string(55, '-') << "\n";

    // Display each category
    for (const CategoryStats& category : categories) {

        double percentage =
            (static_cast<double>(category.count) /
             facilities.size()) * 100.0;

        std::cout << std::left
                  << std::setw(30) << category.category
                  << std::setw(10) << category.count
                  << std::fixed
                  << std::setprecision(1)
                  << percentage << "%\n";
    }

    std::cout << std::string(55, '-') << "\n";

    // Display total
    std::cout << std::left
              << std::setw(30) << "Total"
              << std::setw(10) << facilities.size()
              << "100.0%\n";

    // Restore original output formatting
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}
