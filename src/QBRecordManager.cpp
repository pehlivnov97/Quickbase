#include "QBRecordManager.hpp"

#include <stdexcept>
#include <iostream>

namespace QBManager {

void QBCollectionManager::DeleteRecordByID(uint32_t id)
{
    auto record = m_QBRecords.find(id);
    if (record == m_QBRecords.end()) {
        throw std::runtime_error("Record with ID " + std::to_string(id) + " was not found.");
    }

    DeleteRangeRecords<std::string>(m_byColumn1, record->second.m_column1, record);
    DeleteRangeRecords<long>(m_byColumn2, record->second.m_column2, record);
    DeleteRangeRecords<std::string>(m_byColumn3, record->second.m_column3, record);

    m_QBRecords.erase(id);
}

template<typename T>
void QBCollectionManager::DeleteRangeRecords(std::unordered_multimap<T, QBCollectionRecords::iterator>& range, 
                        T value,
                        QBCollectionRecords::iterator targetRecord)
{
    auto [first, last] = range.equal_range(value);
    for (auto& it = first; it != last; it++) {
        if (it->second == targetRecord) {
            range.erase(it);
            break;
        }
    }
}

void QBCollectionManager::InsertRecord(QBRecord record)
{
    auto [it, inserted] = m_QBRecords.emplace(record.m_id, std::move(record));

    if (inserted) {
        m_byColumn1.emplace(it->second.m_column1, it);
        m_byColumn2.emplace(it->second.m_column2, it);
        m_byColumn3.emplace(it->second.m_column3, it);
    } else {
        throw std::runtime_error("Record with ID " + std::to_string(it->second.m_id) + " already exists.");
    }
}

void QBCollectionManager::InsertRecords(std::vector<QBRecord>& records)
{
    m_QBRecords.reserve(records.size());
    m_byColumn1.reserve(records.size());
    m_byColumn2.reserve(records.size());
    m_byColumn3.reserve(records.size());

    for (const auto& r : records) {
        auto [it, inserted] = m_QBRecords.emplace(r.m_id, std::move(r));
        if (inserted) {
            m_byColumn1.emplace(it->second.m_column1, it);
            m_byColumn2.emplace(it->second.m_column2, it);
            m_byColumn3.emplace(it->second.m_column3, it);
        } else {
            throw std::runtime_error("Record with ID " + std::to_string(it->second.m_id) + " already exists.");
        }
    }
}

size_t QBCollectionManager::Size()
{
    return m_QBRecords.size();
}

void QBCollectionManager::FindByID(const uint32_t id, std::shared_ptr<QBRecord>& record)
{
    auto it = m_QBRecords.find(id);
    if (it == m_QBRecords.end()) {
        throw std::runtime_error("Record with ID " + std::to_string(id) + " was not found.");
    }
    record = std::make_shared<QBRecord>(it->second);
}

void QBCollectionManager::FindByColumn1(const std::string& value, std::vector<QBRecord>& recordsToWrite)
{
    auto [first, last] = m_byColumn1.equal_range(value);
    for (auto& it = first; it != last; it++) {
        recordsToWrite.push_back(it->second->second);
    }
}

void QBCollectionManager::FindByColumn2(const std::string& value, std::vector<QBRecord>& recordsToWrite)
{
    auto [first, last] = m_byColumn2.equal_range(stoul(value));
    for (auto& it = first; it != last; it++) {
        recordsToWrite.push_back(it->second->second);
    }
}

void QBCollectionManager::FindByColumn3(const std::string& value, std::vector<QBRecord>& recordsToWrite)
{
    auto [first, last] = m_byColumn3.equal_range(value);
    for (auto& it = first; it != last; it++) {
        recordsToWrite.push_back(it->second->second);
    }
}


}