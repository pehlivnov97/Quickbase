#ifndef QBRECORDCOLLECTION_HPP
#define QBRECORDCOLLECTION_HPP

#include <cstdint>
#include <string>

namespace QBCollection {

/**
 * @brief Represents a single record stored in the collection.
 *
 * Each record is uniquely identified by its ID and contains three
 * searchable data columns. The collection manager maintains indexes
 * over these fields to support efficient lookup operations.
 */
struct QBRecord {
    /**
     * @brief Unique record identifier.
     */
    uint32_t m_id;

    /**
     * @brief String-based value used for Column1 lookups.
     */
    std::string m_column1;

    /**
     * @brief Numeric value used for Column2 lookups.
     */
    long m_column2;

    /**
     * @brief String-based value used for Column3 lookups.
     */
    std::string m_column3;

    /**
     * @brief Constructs a record with the specified field values.
     *
     * @param id Unique record identifier.
     * @param column1 Column1 value.
     * @param column2 Column2 value.
     * @param column3 Column3 value.
     */
    QBRecord(uint32_t id,
             std::string column1,
             long column2,
             std::string column3)
        : m_id(id),
          m_column1(std::move(column1)),
          m_column2(column2),
          m_column3(std::move(column3))
    {
    }

    QBRecord(const QBRecord&) = default;
    QBRecord(QBRecord&&) = default;
    QBRecord& operator=(const QBRecord&) = default;
    QBRecord& operator=(QBRecord&&) = default;
    ~QBRecord() = default;
};

} // namespace QBCollection
#endif