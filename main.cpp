#include <iostream>
#include <unordered_map>
#include <string>
#include <utility>
#include <algorithm>
#include <memory>

struct Row : std::unordered_map<std::string, std::vector<std::string>> {
    using DataType = std::vector<std::string>;
    using std::unordered_map<std::string, DataType>::operator[];

    Row& operator[](size_t index) {
        size_t currentIndex = 0;
        for (const auto& [key, value] : *this) {
            currentIndex++;
        }
        return *this;
    }
};

struct Table{
    std::string tableName;
    Row rows;

    Table& operator=(const Table& other){
        tableName = other.tableName;
        rows = other.rows;
        return *this;
}
};

void insertValue(Table* table_name, Row::DataType& vec, const std::string& data) {         
    if (table_name) {             
        vec.push_back(data); 
    } 
}

void deleteValue(const Table* table_name, Row::DataType& vec, const std::string& data){
    if(table_name){
        vec.erase(std::remove(vec.begin() + 1, vec.end(), data), vec.end()); 
    }
}

std::unique_ptr<int> indexValue(const Table* table_name, Row::DataType& vec, const std::string& data){
    if(table_name && !vec.empty()){
        auto it = std::find(vec.begin(), vec.end(), data);
        if (it != vec.end()) {
            int index = std::distance(vec.begin(), it);
            std::cout << "Found at index: " << index << "\n";
            return std::make_unique<int>(index);
    } 
    }
    return nullptr;
}

void editActualValue(
    const Table* table_name,
    Row::DataType& vec,
    const std::string& old_data,
    const std::string& new_data
) {
    std::unique_ptr<int> old_value_index = indexValue(table_name, vec, old_data);

    if (old_value_index != nullptr && *old_value_index != 0) {
        vec[*old_value_index] = new_data;
    }
}

bool valueExists(const Table* table, Row::DataType& vec, const std::string& data){
    if(table){
        return true;
    }
    return false; 
}



int main() {

    Table table;
    table.tableName = "NamesTable";
    insertValue(&table, table.rows["Name"], "Header");
    insertValue(&table, table.rows["Name"], "Lefteris");   
    //deleteValue(&table, table.rows["Name"], "Lefteris");

    indexValue(&table, table.rows["Name"],"Lefteris");

    editActualValue(&table, table.rows["Name"],"Lefteris", "Lefteris1");

    for (const auto& [key, values] : table.rows) {
        std::cout << key << ": ";

        for (const auto& value : values) {
            std::cout << value << " ";
        }

        std::cout << "\n";
}
    return 0;
}
