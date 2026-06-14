#ifndef QBRECORDMANAGER_HPP
#define QBRECORDMANAGER_HPP

#include "QBRecordCollection.hpp"

#include <unordered_map>
#include <memory>
#include <vector>

using namespace QBCollection;

namespace QBManager {

/**
 * @brief In-memory collection manager for QBRecord objects.
 *
 * Records are stored in a primary container indexed by record ID and are
 * additionally indexed by selected record columns to support efficient
 * lookup operations.
 *
 * The manager owns all records and maintains the consistency of all
 * secondary indexes during insert and delete operations.
 */
class QBCollectionManager {
    public:

        /**
         * @brief Inserts a single record into the collection.
         *
         * Updates all secondary indexes associated with the record.
         *
         * @param record Record to insert.
         */
        void InsertRecord(QBRecord record);

        /**
         * @brief Inserts multiple records into the collection.
         *
         * Updates all secondary indexes for each inserted record.
         *
         * @param records Collection of records to insert.
         */
        void InsertRecords(std::vector<QBRecord>& records);

        /**
         * @brief Returns the total number of stored records.
         *
         * @return Number of records currently managed by the collection.
         */
        size_t Size();

        /**
         * @brief Removes a record identified by its unique ID.
         *
         * If the record exists, it is removed from both the primary storage
         * and all secondary indexes.
         *
         * @param id Unique record identifier.
         */
        void DeleteRecordByID(uint32_t id);

        /**
         * @brief Retrieves a record by its unique ID.
         *
         * @param id Unique record identifier.
         * @param record Output parameter containing the matching record if found.
         * 
         * @throws std::runtime_error If no record with the specified ID exists.
         */
        void FindByID(const uint32_t id, std::shared_ptr<QBRecord>& record);

        /**
         * @brief Retrieves all records matching the specified Column1 value.
         *
         * If no matching records are found, the output collection remains unchanged.
         * 
         * @param value Column1 value to search for.
         * @param recordsToWrite Output collection populated with matching records.
         */
        void FindByColumn1(const std::string& value, std::vector<QBRecord>& recordsToWrite);

        /**
         * @brief Retrieves all records matching the specified Column2 value.
         *
         * If no matching records are found, the output collection remains unchanged.
         * 
         * @param value Column2 value to search for.
         * @param recordsToWrite Output collection populated with matching records.
         * 
         * @throws std::invalid_argument If the value cannot be converted to a numeric value.
         * @throws std::out_of_range If the converted value is outside the range of long.
         * 
         */
        void FindByColumn2(const std::string& value, std::vector<QBRecord>& recordsToWrite);

        /**
         * @brief Retrieves all records matching the specified Column3 value.
         *
         * If no matching records are found, the output collection remains unchanged.
         * 
         * @param value Column3 value to search for.
         * @param recordsToWrite Output collection populated with matching records.
         */
        void FindByColumn3(const std::string& value, std::vector<QBRecord>& recordsToWrite);

    private:
        /**
         * @brief Primary record storage indexed by record ID.
         */
        using QBCollectionRecords = std::unordered_map<uint32_t, QBRecord>;

        /**
         * @brief Secondary index for string-based record columns.
         *
         * Maps a column value to the corresponding record stored in the
         * primary collection.
         */
        using QBColumnCollectionS = std::unordered_multimap<std::string, QBCollectionRecords::iterator>;

        /**
         * @brief Secondary index for numeric record columns.
         *
         * Maps a column value to the corresponding record stored in the
         * primary collection.
         */
        using QBColumnCollectionL = std::unordered_multimap<long, QBCollectionRecords::iterator>;

        /**
         * @brief Primary record storage.
         */
        QBCollectionRecords m_QBRecords;

        /**
         * @brief Secondary index for Column1 lookups.
         */
        QBColumnCollectionS m_byColumn1;

        /**
         * @brief Secondary index for Column2 lookups.
         */
        QBColumnCollectionL m_byColumn2;

        /**
         * @brief Secondary index for Column3 lookups.
         */
        QBColumnCollectionS m_byColumn3;

        /**
         * @brief Removes a record reference from a secondary index.
         *
         * Used during record deletion to maintain consistency between
         * the primary storage and all secondary indexes.
         *
         * @tparam T Index key type.
         * @param range Secondary index container.
         * @param value Key associated with the record.
         * @param targetRecord Iterator referencing the record to remove.
         */
        template<typename T>
        void DeleteRangeRecords(std::unordered_multimap<T, QBCollectionRecords::iterator>& range, T value, QBCollectionRecords::iterator targetRecord);
};

}// namespace QBCollectionManager

#endif