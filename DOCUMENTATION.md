# Radar Mini - Project Documentation

## Running of this file

cmake --build build
.\output\Debug\radar_mini.exe

## Table of Contents
1. [Project Overview](#project-overview)
2. [System Architecture](#system-architecture)
3. [Data Flow](#data-flow)
4. [Core Modules](#core-modules)
5. [Clustering Algorithm](#clustering-algorithm)
6. [Data Structures](#data-structures)
7. [Processing Pipeline](#processing-pipeline)
8. [Output Files](#output-files)
9. [Build & Execution](#build--execution)

---

## Project Overview

**Radar Mini** is a radar signal processing application designed to:
- Parse pulse descriptor word (PDW) and navigation (NAV) data from CSV files
- Cluster radar pulses by frequency, angle of arrival (AoA), and pulse width (PW)
- Match clustered pulses to known emitters using a lookup table (LUT)
- Generate emitter track files (ETF) with enriched position and attitude data
- Produce aggregated emitter statistics (ETRA)

### Key Objectives
- **Pulse Correlation**: Link radar pulses to navigation data by time alignment
- **Intelligent Clustering**: Group similar pulses with configurable tolerance thresholds
- **Emitter Identification**: Map pulse characteristics to known emitter profiles
- **Track Generation**: Create output records with complete emitter information

---

## System Architecture

### High-Level Component Diagram

```mermaid
graph TB
    Input["CSV Input Files<br/>PDW & NAV Data"]
    
    subgraph Processing["PROCESSING ENGINE"]
        PDWMod["PDW Module<br/>(Pulse Parser)"]
        NAVMod["NAV Module<br/>(Position Parser)"]
        ClusterMod["Clustering Module<br/>(Freq, AoA, PW)"]
        LUTMod["Lookup Table<br/>(Emitter DB)"]
        ETFMod["ETF Module<br/>(Track Writer)"]
        ETRAMod["ETRA Module<br/>(Aggregator)"]
    end
    
    Output["CSV Output Files<br/>emitter_info.csv<br/>analysis.csv"]
    
    Input --> PDWMod
    Input --> NAVMod
    PDWMod --> ClusterMod
    NAVMod --> ETFMod
    ClusterMod --> LUTMod
    LUTMod --> ETFMod
    ETFMod --> ETRAMod
    ETFMod --> Output
    ETRAMod --> Output
    
    style Processing fill:#e1f5ff
    style Input fill:#c8e6c9
    style Output fill:#fff9c4
```

---

## Data Flow

### Complete Processing Pipeline

```mermaid
graph LR
    subgraph Input["INPUT STAGE"]
        A1["PDW CSV<br/>Raw Pulses"]
        A2["NAV CSV<br/>Navigation"]
    end
    
    subgraph Parse["PARSING STAGE"]
        B1["Parse PDW<br/>Records"]
        B2["Parse NAV<br/>Records"]
    end
    
    subgraph Correlation["CORRELATION STAGE"]
        C["Time-Align<br/>PDW ← NAV"]
    end
    
    subgraph Cluster["CLUSTERING STAGE"]
        D1["Cluster by<br/>Frequency"]
        D2["Cluster by<br/>AoA"]
        D3["Cluster by<br/>Pulse Width"]
    end
    
    subgraph Match["MATCHING STAGE"]
        E["Query LUT<br/>Match to Emitter"]
    end
    
    subgraph Output["OUTPUT STAGE"]
        F1["Generate ETF<br/>Track Records"]
        F2["Generate ETRA<br/>Statistics"]
    end
    
    A1 --> B1
    A2 --> B2
    B1 --> C
    B2 --> C
    C --> D1
    D1 --> D2
    D2 --> D3
    D3 --> E
    E --> F1
    E --> F2
    
    style Input fill:#c8e6c9
    style Parse fill:#bbdefb
    style Correlation fill:#ffe0b2
    style Cluster fill:#f8bbd0
    style Match fill:#e1bee7
    style Output fill:#fff9c4
```

---

## Core Modules

### 1. PDW Module (`src/pdw.cpp` / `include/pdw.hpp`)

**Purpose**: Parse and validate pulse descriptor word records

**Key Class: `pdwRecord`**
```
Timing Information:
  • time              - Relative pulse detection time
  • timeSec           - Absolute time in seconds
  • freqMHz           - Carrier frequency (MHz)
  • pwUs              - Pulse width (microseconds)

Signal Characteristics:
  • ampDbm            - Signal amplitude (dBm)
  • bandwidthMHz      - Bandwidth (MHz)
  • ch1Amp - ch4Amp   - Per-channel amplitudes (dBm)

Direction Finding:
  • directionDeg      - Angle of arrival (degrees)
  • dfQuality         - DF quality indicator
  • dfMaxHitBin       - Best DF bin

Spatial Information (enriched from NAV):
  • lat, lon          - Geographic position
  • pitch, roll       - Aircraft attitude
  • trueHeading       - Heading angle

Quality Flags:
  • pwFlag            - Pulse width validity
  • rollFlag          - Roll data validity
  • pitchFlag         - Pitch data validity
  • navValid          - Navigation data available
  • dfValid           - Direction finding valid
  • ampInvalid        - Amplitude invalid flag
```

### 2. NAV Module (`src/nav.cpp` / `include/nav.hpp`)

**Purpose**: Parse navigation data and provide position/attitude context

**Key Class: `navRecord`**
```
Position:
  • lat               - Latitude (degrees)
  • lon               - Longitude (degrees)
  • alti              - Altitude (meters)

Orientation:
  • yaw               - Yaw angle
  • pitch             - Pitch angle
  • roll              - Roll angle

Timing:
  • time              - Navigation time sample
```

**Key Function**: `normalizeTime()` - Ensures consistent time alignment between PDW and NAV data

### 3. Clustering Module (`utils/usrc/cluster.cpp` / `utils/uinclude/cluster.hpp`)

**Purpose**: Group pulses by similar characteristics using hierarchical clustering

**Clustering Strategy - Three-Level Hierarchy**:

```mermaid
graph TD
    A["Input Pulses"] --> B["LEVEL 1: Cluster by Frequency"]
    B --> B1["Freq Group 1<br/>freq_center = 500 MHz"]
    B --> B2["Freq Group 2<br/>freq_center = 750 MHz"]
    
    B1 --> C1["LEVEL 2: Cluster by AoA"]
    B2 --> C2["LEVEL 2: Cluster by AoA"]
    
    C1 --> C1A["AoA Group 1a<br/>aoa_center = 45°"]
    C1 --> C1B["AoA Group 1b<br/>aoa_center = 65°"]
    
    C1A --> D1A["LEVEL 3: Cluster by PW"]
    C1B --> D1B["LEVEL 3: Cluster by PW"]
    
    D1A --> D1A1["Final Cluster 1<br/>pw_center = 10 µs"]
    D1A --> D1A2["Final Cluster 2<br/>pw_center = 20 µs"]
    
    style A fill:#c8e6c9
    style B fill:#bbdefb
    style C1A fill:#ffe0b2
    style C1B fill:#ffe0b2
    style D1A1 fill:#f8bbd0
    style D1A2 fill:#f8bbd0
```

#### Clustering Algorithm Details

**Level 1: Frequency Clustering**
```cpp
Algorithm: Incremental Cluster Assignment
For each pulse p in input_pulses:
  1. Get frequency f = p.freqMHz
  2. For each existing cluster C:
     - Check if (max(C) - min(C)) + 2*tolerance >= f
     - If yes, assign p to C and update min/max/center
  3. If no match found, create new frequency cluster with p
```

**Tolerance-Based Acceptance**:
- When a new pulse arrives with frequency `f_new`
- Existing cluster has `[f_min, f_max]` range
- Proposed new range: `[min(f_min, f_new), max(f_max, f_new)]`
- **Accept if**: `(new_max - new_min) ≤ 2 × tolerance`
- **Center**: `(f_min + f_max) / 2`

**Level 2 & 3: Same logic applied to AoA and PW**

#### Key Classes

```cpp
class clusterFreq {
  • freqmin, freqmax, freqcenter
  • rowStore[]              - Pulses in cluster
  • canAccept(freq, tolerance) - Validates new pulse
  • addFreq(pulse, freq)    - Adds pulse to cluster
}

class clusterAoa {                    // Identical structure
  • aoamin, aoamax, aoacenter
  • rowStore[]
}

class clusterPw {                     // Identical structure
  • pwmin, pwmax, pwcenter
  • rowStore[]
}
```

### 4. Lookup Table (LUT) Module (`utils/usrc/lut.cpp` / `utils/uinclude/lut.hpp`)

**Purpose**: Store and query known emitter profiles for identification

**Function**: Maps clustered pulse characteristics to emitter IDs based on:
- Frequency ranges
- Angle of arrival patterns
- Pulse width signatures
- Historical emitter databases

### 5. ETF Module (`src/etf.cpp` / `include/etf.hpp`)

**Purpose**: Generate emitter track file records with complete information

**Key Class: `etfRecord`**
```
Emitter Identification:
  • emitter_id        - Unique emitter identifier

Timing & Arrival:
  • time_s            - Time of receipt (seconds)
  • toa_us            - Time of arrival (microseconds)

Signal Parameters:
  • freq_mhz          - Frequency (MHz)
  • pw_us             - Pulse width (microseconds)
  • amp_dbm           - Amplitude (dBm)
  • bw_mhz            - Bandwidth (MHz)

Direction Finding:
  • direction_deg     - Angle of arrival (degrees)
  • df_quality        - DF confidence (0-100)

Navigation Context:
  • lat_deg, lon_deg  - Geographic position
  • alt_m             - Altitude (meters)
  • heading_deg       - Platform heading
  • roll_deg, pitch_deg - Platform attitude

Data Quality Flags:
  • nav_valid         - Navigation data valid
  • df_valid          - Direction finding valid
  • amp_invalid       - Amplitude unreliable

Channel Amplitudes:
  • ch1_amp - ch4_amp - Per-channel levels (dBm)
```

### 6. ETRA Module (`src/erta.cpp` / `include/etra.hpp`)

**Purpose**: Aggregate emitter statistics over time

**Key Structure: `etra`**
```
Emitter Identity:
  • emitter_id        - Emitter identifier

Temporal Bounds:
  • start_time_s      - First pulse detection
  • end_time_s        - Last pulse detection
  • duration_s        - Total track duration
  • pulse_count       - Total pulses received

Frequency Statistics:
  • freq_mean_mhz     - Average frequency
  • freq_min_mhz      - Minimum frequency
  • freq_max_mhz      - Maximum frequency

Pulse Width Statistics:
  • pw_mean_us        - Average pulse width
  • pw_min_us         - Minimum pulse width
  • pw_max_us         - Maximum pulse width

Amplitude Statistics:
  • amp_mean_dbm      - Average signal level
  • amp_min_dbm       - Minimum signal level
  • amp_max_dbm       - Maximum signal level
```

---

## Clustering Algorithm

### Thought Process & Design Philosophy

#### Why Multi-Level Clustering?

Radar emitters are characterized by multiple correlated parameters:
- **Frequency Stability**: Emitters operate on specific frequency bands with narrow variation
- **Directional Patterns**: Each emitter has a predictable AoA relative to receiver
- **Pulse Characteristics**: Emitters use fixed pulse width settings

**Single-parameter clustering would fail** because:
```
Example: Two emitters at same frequency
  Emitter A: Freq=500 MHz, AoA=45°, PW=10 µs
  Emitter B: Freq=500 MHz, AoA=65°, PW=20 µs
  → Frequency-only clustering mixes them
  
Three-level clustering succeeds:
  Step 1: Same frequency → same freq group ✓
  Step 2: Different AoA → separate AoA clusters ✓
  Step 3: Different PW → separate final clusters ✓
```

#### Tolerance Parameter Strategy

**Tolerance values represent the acceptable variance in signal characteristics**:

```
Frequency Tolerance (typically 2-5 MHz):
  • Accounts for: frequency drift, receiver tuning bandwidth
  • Rule: Cluster spans ≤ 2×tolerance
  
AoA Tolerance (typically 2-5 degrees):
  • Accounts for: platform motion, DF measurement error
  • Rule: Cluster spans ≤ 2×tolerance
  
Pulse Width Tolerance (typically 2-5 microseconds):
  • Accounts for: pulse shape variations, measurement noise
  • Rule: Cluster spans ≤ 2×tolerance
```

#### Incremental Assignment Strategy

**Why incremental?** Maintains computational efficiency O(n·m) where:
- n = number of input pulses
- m = number of clusters

```
Traditional clustering (K-means) requires:
  • Multiple iterations
  • Centroid recalculation
  • High computational cost

Incremental approach:
  • Single pass through data
  • Linear time complexity
  • Suitable for real-time processing
```

#### Example Walkthrough

```
Given 10 pulses with frequencies: [500, 501, 502, 750, 752, 800, 805, 1000, 1005, 1010]
Tolerance: 2 MHz

Cluster 1: [500, 501, 502]
  • Start: Create cluster with 500
  • Pulse 501: canAccept(501, 2.0) → max-min = 1 ≤ 4 ✓ Add to Cluster 1
  • Pulse 502: canAccept(502, 2.0) → max-min = 2 ≤ 4 ✓ Add to Cluster 1
  • freq_center = (500 + 502) / 2 = 501 MHz

Cluster 2: [750, 752]
  • Start: Create cluster with 750
  • Pulse 752: canAccept(752, 2.0) → max-min = 2 ≤ 4 ✓ Add to Cluster 2
  • freq_center = (750 + 752) / 2 = 751 MHz

Cluster 3: [800, 805]
  • Start: Create cluster with 800
  • Pulse 805: canAccept(805, 2.0) → max-min = 5 ≤ 4 ✗ Create Cluster 3
  • Actually: New cluster for 805 since range exceeds tolerance

... and so on
```

### Clustering Pseudocode

```cpp
function clusterByFreq(pulses[], tolerance):
    clusters = []
    
    for each pulse p in pulses:
        assigned = false
        
        for each cluster C in clusters:
            if C.canAccept(p.frequency, tolerance):
                C.addFreq(p, p.frequency)
                assigned = true
                break  // Assign to first compatible cluster
        
        if not assigned:
            newCluster = Cluster()
            newCluster.freqmin = p.frequency
            newCluster.freqmax = p.frequency
            newCluster.freqcenter = p.frequency
            newCluster.rowStore.push(p)
            clusters.append(newCluster)
    
    return clusters


function canAccept(cluster, newFreq, tolerance):
    // Check if adding new frequency keeps range within bounds
    proposedMin = min(cluster.freqmin, newFreq)
    proposedMax = max(cluster.freqmax, newFreq)
    
    // Range must not exceed 2× tolerance
    return (proposedMax - proposedMin) <= 2.0 × tolerance


function addFreq(cluster, pulse, frequency):
    cluster.freqmin = min(cluster.freqmin, frequency)
    cluster.freqmax = max(cluster.freqmax, frequency)
    cluster.freqcenter = (cluster.freqmin + cluster.freqmax) / 2.0
    cluster.rowStore.push(pulse)
```

---

## Data Structures

### Input CSV Formats

#### PDW CSV Format
```
time, freqMHz, pwUs, ampDbm, directionDeg, dfQuality, jammerBlanking, 
bandwidthMHz, ch1Amp, ch2Amp, ch3Amp, ch4Amp, totalHitCount, maxHitCount, dfMaxHitBin
```

#### NAV CSV Format
```
time, latitude, longitude, altitude, yaw, pitch, roll
```

### Output CSV Formats

#### emitter_info.csv (ETF Records)
```
emitter_id, time_s, toa_us, freq_mhz, pw_us, amp_dbm, bw_mhz, direction_deg, df_quality,
lat_deg, lon_deg, alt_m, heading_deg, roll_deg, pitch_deg, nav_valid, df_valid, 
amp_invalid, ch1_amp_dbm, ch2_amp_dbm, ch3_amp_dbm, ch4_amp_dbm
```

#### analysis.csv (ETRA Aggregates)
```
emitter_id, start_time_s, end_time_s, duration_s, pulse_count,
freq_mean_mhz, freq_min_mhz, freq_max_mhz,
pw_mean_us, pw_min_us, pw_max_us,
amp_mean_dbm, amp_min_dbm, amp_max_dbm
```

---

## Processing Pipeline

### Detailed Processing Steps

```mermaid
sequenceDiagram
    participant Main
    participant PDWParser
    participant NAVParser
    participant TimeAlign
    participant Clustering
    participant LUT
    participant ETFWriter
    participant ETRAWriter

    Main->>PDWParser: Parse all PDW records
    PDWParser-->>Main: pdwRecord[]
    
    Main->>NAVParser: Parse all NAV records
    NAVParser-->>Main: navRecord[]
    
    Main->>TimeAlign: Match PDW by timestamp
    TimeAlign-->>Main: pdwRecord[] (enriched)
    
    Main->>Clustering: Cluster by Freq
    Clustering-->>Main: clusterFreq[]
    
    Main->>Clustering: For each FreqCluster:<br/>Cluster by AoA
    Clustering-->>Main: clusterAoa[]
    
    Main->>Clustering: For each AoaCluster:<br/>Cluster by PW
    Clustering-->>Main: clusterPw[]
    
    Main->>LUT: Query emitter for<br/>each final cluster
    LUT-->>Main: emitter_id
    
    Main->>ETFWriter: Write enriched<br/>pulse records
    ETFWriter-->>Main: emitter_info.csv
    
    Main->>ETRAWriter: Aggregate statistics
    ETRAWriter-->>Main: analysis.csv
```

### Time Alignment Process

```
PDW Record Time:   ────┬────┬────┬────┬────┬─────
                      500  501  502  510  515   520
                       
NAV Records:       ─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─
                   0 1 2 3 4 5 6 7 8 9...   ...50

For PDW @ time=501:
  Find NAV records before and after
  → Interpolate position/attitude
  → Enrich PDW with navigation data
```

---

## Output Files

### Output Directory Structure
```
radar_mini/
├── output/
│   ├── emitter_info.csv       # All ETF records (detailed pulses)
│   ├── analysis.csv           # ETRA records (aggregated statistics)
│   └── Debug/                 # Build artifacts
```

### Data Quality Indicators

**Quality Flags in ETF Records**:
- `nav_valid`: 1 if NAV data was successfully correlated, 0 otherwise
- `df_valid`: 1 if direction finding is reliable, 0 if degraded
- `amp_invalid`: 1 if amplitude measurement failed validation

---

## Build & Execution

### Build Process

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build project
cmake --build .

# Output executable: output/radar_mini.exe
```

### Project Structure

```
radar_mini/
├── CMakeLists.txt              # Build configuration
├── main.cpp                    # Entry point & pipeline orchestration
├── include/                    # Header files
│   ├── pdw.hpp                 # PDW definitions
│   ├── nav.hpp                 # NAV definitions
│   ├── etf.hpp                 # ETF definitions
│   └── etra.hpp                # ETRA definitions
├── src/                        # Implementation files
│   ├── pdw.cpp
│   ├── nav.cpp
│   ├── etf.cpp
│   └── erta.cpp
├── utils/
│   ├── uinclude/
│   │   ├── cluster.hpp         # Clustering algorithm
│   │   └── lut.hpp             # Lookup table
│   └── usrc/
│       ├── cluster.cpp
│       └── lut.cpp
├── output/                     # Output files
│   ├── emitter_info.csv
│   ├── analysis.csv
│   └── Debug/
└── DOCUMENTATION.md            # This file
```

### Execution

```bash
# Run from project root
./output/radar_mini.exe

# Console output shows:
# - Processing status
# - File I/O operations
# - Number of pulses parsed
# - Number of clusters formed
# - Execution time
```

### Configuration Points

In `main.cpp`, modify these paths for different data sources:

```cpp
std::ifstream pdwfile(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80.csv)");
std::ifstream navfile(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80_NavData.csv)");
```

---

## Summary

**Radar Mini** implements a sophisticated multi-stage radar pulse processing pipeline:

1. **Input**: Reads radar pulses (PDW) and platform navigation (NAV) data
2. **Parsing**: Validates and structures CSV data into memory
3. **Correlation**: Aligns pulse timing with navigation timestamps
4. **Clustering**: Groups similar pulses using three-level hierarchical clustering by frequency, AoA, and pulse width
5. **Identification**: Queries LUT to assign emitter identities
6. **Output**: Generates detailed track records (ETF) and statistical summaries (ETRA)

The clustering algorithm's multi-level approach effectively distinguishes between multiple emitters sharing similar but not identical characteristics, enabling accurate signal intelligence processing.
