#include <benchmark/benchmark.h>
#include "QBRecordManager.hpp"

#include <string>
#include <memory>

using namespace QBManager;
using namespace std;


struct QBRecordBase
{
    uint column0; // unique id column
    std::string column1;
    long column2;
    std::string column3;
};

typedef std::vector<QBRecordBase> QBRecordCollectionBase;

QBRecordCollectionBase QBFindMatchingRecords(const QBRecordCollectionBase& records, const std::string& columnName, const std::string& matchString)
{
    QBRecordCollectionBase result;
    std::copy_if(records.begin(), records.end(), std::back_inserter(result), [&](QBRecordBase rec){
        if (columnName == "column0") {
            uint matchValue = std::stoul(matchString);
            return matchValue == rec.column0;
        } else if (columnName == "column1") {
            return rec.column1.find(matchString) != std::string::npos;
        } else if (columnName == "column2") {
            long matchValue = std::stol(matchString);
            return matchValue == rec.column2;
        } else if (columnName == "column3") {
            return rec.column3.find(matchString) != std::string::npos;
        } else {
            return false;
        }
    });
    return result;
}

QBRecordCollectionBase populateDummyData(const std::string& prefix, int numRecords)
{
    QBRecordCollectionBase data;
    data.reserve(numRecords);
    for (uint i = 0; i < numRecords; i++)
        {
        QBRecordBase rec = { i, prefix + std::to_string(i), i % (numRecords/10), std::to_string(i) + prefix };
        data.emplace_back(rec);
        }
    return data;
}

// Benchmarks
static void BM_FindMatchingRecords_Base(benchmark::State& state)
{
    auto data = populateDummyData("testdata", state.range(0));
    int recordId{700};
    
    for (auto _ : state) {
        auto filteredSet = QBFindMatchingRecords(data, "column0", "700");
        auto filteredSet2 = QBFindMatchingRecords(data, "column1", "testdata700");
        auto filteredSet3 = QBFindMatchingRecords(data, "column2", "700");
        auto filteredSet4 = QBFindMatchingRecords(data, "column3", "700testdata");
        benchmark::DoNotOptimize(filteredSet);
        benchmark::DoNotOptimize(filteredSet2);
        benchmark::DoNotOptimize(filteredSet3);
        benchmark::DoNotOptimize(filteredSet4);
    }
    state.SetComplexityN(state.range(0));
}

static void BM_FindMatchingRecords(benchmark::State& state)
{
    QBCollectionManager qbManager;
    string prefix{"testdata"};
    int recordId{700};
    
    for (uint32_t i = 0; i < state.range(0); i++) {
        QBRecord rec = { i, prefix + std::to_string(i), i % (state.range(0)/10), std::to_string(i) + prefix };
        qbManager.InsertRecord(rec);
    }
    
    shared_ptr<QBRecord> p_record;
    vector<QBRecord> v1;
    vector<QBRecord> v2;
    vector<QBRecord> v3;

    for (auto _ : state)
    {
        qbManager.FindByID(recordId, p_record);
        qbManager.FindByColumn1("testdata700", v1);
        qbManager.FindByColumn2("700", v2);
        qbManager.FindByColumn3("700testdata", v3);

        benchmark::DoNotOptimize(p_record);
        benchmark::DoNotOptimize(v1);
        benchmark::DoNotOptimize(v2);
        benchmark::DoNotOptimize(v3);

        state.PauseTiming();
        p_record.reset();
        v1.clear(); v2.clear(); v3.clear();
        state.ResumeTiming();
    }
    state.SetComplexityN(state.range(0));
}

static void BM_PopulateEntries_Base(benchmark::State& state)
{
    string prefix{"testdata"};
    for (auto _ : state) {
        auto l = populateDummyData(prefix, state.range(0));

        benchmark::DoNotOptimize(l);
    }

    state.SetComplexityN(state.range(0));
}

static void BM_PopulateEntries(benchmark::State& state)
{    
    string prefix{"testdata"};
    for (auto _ : state) {    
        QBCollectionManager qbManager;
        state.PauseTiming();
        vector<QBRecord> data;
        data.reserve(state.range(0));
        for (uint i = 0; i < state.range(0); i++) {    
            QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
            data.emplace_back(rec);
        }
        state.ResumeTiming();
        qbManager.InsertRecords(data);

        benchmark::DoNotOptimize(qbManager);
    }

    state.SetComplexityN(state.range(0));
}

static void BM_DeleteRecord(benchmark::State& state)
{
    string prefix{"testdata"};
    for (auto _ : state) {
        QBCollectionManager qbManager;
        state.PauseTiming();
        vector<QBRecord> data;
        data.reserve(state.range(0));
        for (uint i = 0; i < state.range(0); i++) {    
            QBRecord rec = { i, prefix + std::to_string(i), i % 100, std::to_string(i) + prefix };
            data.emplace_back(rec);
        }
        qbManager.InsertRecords(data);
        state.ResumeTiming();

        qbManager.DeleteRecordByID(0);
        qbManager.DeleteRecordByID(state.range(0)/2);
        qbManager.DeleteRecordByID(state.range(0) - 1);
        
        benchmark::DoNotOptimize(qbManager);
    }

    state.SetComplexityN(state.range(0));
}

BENCHMARK(BM_FindMatchingRecords)
    ->RangeMultiplier(2)
    ->Range(1000, 1000000)
    ->Complexity();

BENCHMARK(BM_FindMatchingRecords_Base)
    ->RangeMultiplier(2)
    ->Range(1000, 1000000)
    ->Complexity();

BENCHMARK(BM_PopulateEntries)
    ->RangeMultiplier(2)
    ->Range(1000, 1000000)
    ->Complexity();

BENCHMARK(BM_PopulateEntries_Base)
    ->RangeMultiplier(2)
    ->Range(1000, 1000000)
    ->Complexity();

BENCHMARK(BM_DeleteRecord)
    ->RangeMultiplier(2)
    ->Range(1000, 1000000)
    ->Complexity();

BENCHMARK_MAIN();