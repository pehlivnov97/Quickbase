# QBCollection Benchmark Report

## Test Environment

### Hardware

| Component | Specification |
|------------|--------------|
| CPU | 8 Logical CPUs @ 4.38 GHz |
| L1 Data Cache | 32 KiB × 4 |
| L1 Instruction Cache | 32 KiB × 4 |
| L2 Cache | 256 KiB × 4 |
| L3 Cache | 8 MiB Shared |

### Benchmark Framework

Google Benchmark

---

# Benchmark Methodology

The benchmarks measure record lookup performance across dataset sizes ranging from 1,000 to 1,000,000 records.

Two implementations were evaluated:

## Indexed Implementation
- Uses secondary hash-based indexes
- Avoids full dataset scans
- Direct key → bucket lookup

## Baseline Implementation
- Performs full linear scan
- No auxiliary indexing structures
- Compares every record sequentially

---

# Metric Definitions

| Metric | Description |
|--------|-------------|
| Time | Wall-clock time per iteration |
| CPU | CPU time per iteration |
| Iterations | Number of benchmark repetitions |
| Big-O | Estimated asymptotic complexity |
| RMS | Error of complexity model fit |

---

# Indexed Implementation

## Results

| Records | Time (ns) |
|---------:|----------:|
| 1,000 | 330 |
| 8,192 | 506 |
| 16,384 | 475 |
| 131,072 | 481 |
| 1,000,000 | 482 |

---

## Complexity Analysis

| Metric | Value |
|--------|------|
| Big-O Estimate | O(1) |
| Coefficient | ~447 ns |
| RMS Error | 13% |

Note: In practice, complexity is O(1 + k), where k is the number of matching records.

---

## Scaling Behavior

Across a 1000× increase in dataset size, runtime remains stable:

- 1,000 → 1,000,000 records
- ~330 ns → ~500 ns

This demonstrates that lookup time is independent of dataset size.

---

## Performance Characteristics

Execution cost is dominated by:

- Hash computation
- Hash bucket access
- Pointer dereferencing
- Iteration over matching results

---

## Variance Analysis

Small fluctuations in runtime are caused by:

- CPU cache effects (L1/L2 behavior)
- Memory alignment of buckets
- Branch prediction variability
- OS scheduling noise

These effects do not indicate algorithmic degradation.

---

## Conclusion

The indexed implementation achieves near constant-time lookup.

At 1,000,000 records, lookup time remains approximately:

- ~0.5 microseconds

This represents a significant improvement over linear scanning.

---

# Baseline Implementation

## Results

| Records | Time (ns) |
|---------:|----------:|
| 1,000 | 95,019 |
| 8,192 | 803,781 |
| 65,536 | 6,911,041 |
| 131,072 | 15,997,215 |
| 1,000,000 | 124,682,841 |

---

## Complexity Analysis

| Metric | Value |
|--------|------|
| Big-O Estimate | O(N) |
| Coefficient | ~123.68 N |
| RMS Error | 3% |

The model shows a strong linear relationship between dataset size and runtime.

---

## Scaling Behavior

- 1,000 → 1,000,000 records (~1000× increase)
- Runtime: 95 µs → 124 ms (~1300× increase)

Doubling dataset size approximately doubles execution time.

---

## Performance Characteristics

Each query performs a full sequential scan:

- Iterates over all records
- Compares column value per record
- Filters matching entries

Cost increases directly with dataset size.

---

## Memory & Cache Behavior

Strengths:
- Sequential memory access
- Predictable iteration pattern

Weaknesses:
- Cache misses increase with dataset size
- Working set exceeds CPU cache at scale
- No ability to skip irrelevant records

---

## Conclusion

The baseline implementation demonstrates O(N) behavior.

At 1,000,000 records, lookup time is approximately:

- ~125 milliseconds

This makes it unsuitable for large-scale or real-time workloads.

---

# Comparison Summary

| Property | Indexed | Baseline |
|----------|--------|----------|
| Complexity | O(1 + k) | O(N) |
| 1M lookup time | ~0.5 µs | ~125 ms |
| Scalability | Excellent | Poor |
| Cache behavior | Localized | Full scan |

---

# Final Conclusion

The benchmark clearly demonstrates the advantage of indexed data structures.

- Indexed approach removes dependency on dataset size
- Baseline approach scales linearly and becomes impractical at scale

For large datasets with frequent queries:

Indexed structures are required for scalable performance.

# Design Tradeoffs

The current implementation prioritizes read performance and scalable lookup
over memory efficiency and write cost.

This section summarizes the key tradeoffs made in the design.

---

## 1. Memory vs Speed

The indexed implementation uses additional memory to store secondary indexes:

- Primary storage: `unordered_map<ID, Record>`
- Secondary indexes: `unordered_multimap<Key, Iterator>`

### Tradeoff

| Benefit | Cost |
|--------|------|
| O(1) lookup time | Increased memory usage |
| Fast queries | Duplicate index storage |

This design explicitly trades memory overhead for predictable query latency.

---

## 2. Read Performance vs Write Performance

### Reads
- Extremely fast (sub-microsecond)
- Independent of dataset size

### Writes
- More expensive than baseline
- Requires updating multiple indexes

Operations affected:
- Insert
- Delete

### Tradeoff

| Read | Write |
|------|------|
| O(1 + k) | O(number of indexes) |

This makes the system **read-optimized**.

---

## 3. Complexity vs Simplicity

### Baseline implementation
- Simple linear scan
- No synchronization issues
- Minimal code complexity

### Indexed implementation
- Requires index maintenance
- More complex correctness guarantees
- Higher implementation complexity

### Tradeoff

| Simplicity | Performance |
|------------|-------------|
| Baseline | Indexed |

The chosen design favors performance over simplicity.

---

## 4. Consistency vs Performance

Maintaining multiple indexes introduces the need for:

- Consistent updates across all structures
- Careful deletion handling
- Risk of desynchronization bugs

### Tradeoff

| Consistency Risk | Performance Gain |
|------------------|------------------|
| Higher complexity | Much faster reads |

---

## Final Design Decision

This implementation is optimized for:

- High-frequency read queries
- Large dataset scalability
- Predictable lookup latency

It is not optimized for:

- Minimal memory usage
- Cheap inserts/deletes
- Simple implementation

---

## Summary

The system is a classic **read-optimized indexed in-memory database design**, where:

- Memory is exchanged for speed
- Write complexity is exchanged for query performance
- Simplicity is exchanged for scalability