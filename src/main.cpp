#include "QBRecordManager.hpp"
#include "QBRecordCollection.hpp"
#include <chrono>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include <memory>

using namespace QBManager;
using namespace QBCollection;

int main()
{
    QBCollectionManager qbManager;
    std::vector<QBRecord> records;
    std::string prefix{"testdata"};
    size_t recordsNum{1000};
    std::shared_ptr<QBRecord> p_record;
    std::vector<QBRecord> finds;

    std::cout << "Generating records..." << std::endl;
    for (size_t i = 0; i < recordsNum; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        records.push_back(rec);
    }
    
    std::cout << std::endl << "Inserting Records in base..." << std::endl;
    qbManager.InsertRecords(records);
    bool sharedPtrUnique{false};
    try {

        std::cout << std::endl << "Delete record with id=0" << std::endl;
        qbManager.DeleteRecordByID(0);

        std::cout << std::endl << "Try to fetch record with id=0" << std::endl;
        qbManager.FindByID(0, p_record);

        sharedPtrUnique = p_record.unique();

    } catch(const std::exception& ex) {
        std::cout << ex.what() << std::endl;
        sharedPtrUnique = false;
    }

    if (!sharedPtrUnique) {
        qbManager.FindByID(1, p_record);

        sharedPtrUnique = p_record.unique();
    }


    auto DisplayRecords = [](std::vector<QBRecord>& recs) {
        for (const auto& f : recs) {
            std::cout << "id=" << f.m_id 
                  << " column1=" << f.m_column1
                  << " column2=" << f.m_column2
                  << " column3=" << f.m_column3
                  << std::endl;
        }
        std::cout << std::endl;
    };

    if (sharedPtrUnique) {
        std::cout << std::endl << "Fetching from column1 all records with value=testdata10" << std::endl;
        qbManager.FindByColumn1(std::string("testdata10"), finds);
        DisplayRecords(finds);

        finds.clear();
        std::cout << std::endl << "Fetching from column2 all records with value=10" << std::endl;
        qbManager.FindByColumn2(std::string("10"), finds);
        DisplayRecords(finds);
        
        finds.clear();
        std::cout << std::endl << "Fetching from column3 all records with value=10testdata" << std::endl;
        qbManager.FindByColumn3(std::string("10testdata"), finds);
        DisplayRecords(finds);
    }

    return 0;
}