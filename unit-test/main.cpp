#include <gtest/gtest.h>
#include <exception>
#include <memory>

#include "QBRecordManager.hpp"

using namespace std;
using namespace QBManager;

TEST(QBCollectionManager, InsertRecord)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    EXPECT_EQ(qbManager.Size(), recordsSize);
}

TEST(QBCollectionManager, TryToInsertExistingID)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    bool flag{false};
    try {
        QBRecord rec = { 1, prefix + std::to_string(1), 1 % 100, std::to_string(1) + prefix };
        qbManager.InsertRecord(rec);
    } catch (const runtime_error& ex) {
        flag = true;
    }

    EXPECT_TRUE(flag);
    EXPECT_EQ(qbManager.Size(), recordsSize);
}

TEST(QBCollectionManager, FetchRecordByID)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    shared_ptr<QBRecord> p_record;
    qbManager.FindByID(2, p_record);

    EXPECT_EQ(p_record->m_id, 2);
    EXPECT_EQ(p_record->m_column1, "testdata2");
    EXPECT_EQ(p_record->m_column2, 2);
    EXPECT_EQ(p_record->m_column3, "2testdata");
}

TEST(QBCollectionManager, TryToFetchRecordByWrongID)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    bool flag{false};
    try {
        shared_ptr<QBRecord> p_record;
        qbManager.FindByID(22, p_record);
    } catch(const runtime_error& ex) {
        flag = true;
    }

    EXPECT_TRUE(flag);
}

TEST(QBCollectionManager, DeleteRecordByID)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    qbManager.DeleteRecordByID(4);

    EXPECT_EQ(qbManager.Size(), recordsSize-1);
}

TEST(QBCollectionManager, TryToDeleteNonExistingID)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    bool flag{false};
    try {
        qbManager.DeleteRecordByID(22);
    } catch(const runtime_error& ex) {
        flag = true;
    }

    EXPECT_TRUE(flag);
}

TEST(QBCollectionManager, DeleteRecordByIdButKeepTheOtherRecordsWithEqualColumnValue)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};

    int recordsSize{10};
    for (uint32_t i = 0; i < recordsSize; i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }

    QBRecord rec = { 10, prefix + std::to_string(1), 1 % 100, std::to_string(1) + prefix };
    qbManager.InsertRecord(rec);

    vector<QBRecord> records;
    qbManager.FindByColumn1("testdata1", records);
    EXPECT_EQ(records.size(), 2);
    EXPECT_EQ(qbManager.Size(), recordsSize+1);
    
    qbManager.DeleteRecordByID(10);
    records.clear();
    qbManager.FindByColumn1("testdata1", records);
    EXPECT_EQ(records.size(), 1);
    EXPECT_EQ(qbManager.Size(), recordsSize);

    qbManager.InsertRecord(rec);
    records.clear();
    qbManager.FindByColumn2("1", records);
    EXPECT_EQ(records.size(), 2);
    EXPECT_EQ(qbManager.Size(), recordsSize+1);

    records.clear();
    qbManager.FindByColumn3("1testdata", records);
    EXPECT_EQ(records.size(), 2);
    EXPECT_EQ(qbManager.Size(), recordsSize+1);
}