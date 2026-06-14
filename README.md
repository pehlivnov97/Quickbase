# QB Collection Manager

## Overview

QB Collection Manager is an in-memory record management system implemented in C++. It provides efficient storage, retrieval, and deletion of records using a primary index and multiple secondary indexes.

The project demonstrates:

* Use of STL containers (`std::unordered_map`, `std::unordered_multimap`)
* Multi-index data access patterns
* Efficient record lookup by multiple fields
* Unit testing using Google Test
* Performance benchmarking using Google Benchmark

## Record Structure

Each record consists of the following fields:

| Field   | Type          | Description               |
| ------- | ------------- | ------------------------- |
| ID      | `uint32_t`    | Unique record identifier  |
| Column1 | `std::string` | String-based lookup field |
| Column2 | `long`        | Numeric lookup field      |
| Column3 | `std::string` | String-based lookup field |

Example:

```cpp
QBRecord record{
    1,
    "CustomerA",
    100,
    "RegionWest"
};
```

## Design

### Primary Storage

Records are stored in a hash map indexed by record ID:

```cpp
std::unordered_map<uint32_t, QBRecord>
```

### Secondary Indexes

To support efficient searches, the collection manager maintains additional indexes:

* Column1 → Record
* Column2 → Record
* Column3 → Record

These indexes are implemented using:

```cpp
std::unordered_multimap
```

allowing multiple records to share the same column value.

## Supported Operations

### Insert Record

```cpp
InsertRecord(record);
```

Adds a record and updates all secondary indexes.

### Insert Multiple Records

```cpp
InsertRecords(records);
```

Adds multiple records in a single operation.

### Find by ID

```cpp
FindByID(id, result);
```

Retrieves a record using its unique identifier.

### Find by Column

```cpp
FindByColumn1(value, results);
FindByColumn2(value, results);
FindByColumn3(value, results);
```

Returns all matching records for the specified column value.

### Delete Record

```cpp
DeleteRecordByID(id);
```

Removes the record from primary storage and all secondary indexes.

## Error Handling

The collection manager throws `std::runtime_error` for invalid operations.

Examples:

* Attempting to insert a duplicate ID
* Accessing a non-existent record

Example message:

```text
Cannot insert record: ID 100 already exists.
```

## Build

### Requirements

* C++17 or newer
* CMake 3.20+
* Google Test
* Google Benchmark

### Configure

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```
### Running Basic Functionalities

```bash
./build/src/quickbase
```

## Running Unit Tests

```bash
./build/unit-test/unit_test
```

## Running Benchmarks

```bash
./build/benchmark/benchmark_test
```

Example benchmark scenarios:

* Insert records
* Find record by ID
* Find records by Column1
* Find records by Column2
* Find records by Column3
* Delete records