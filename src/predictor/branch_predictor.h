#ifndef BRANCH_PREDICTOR_H
#define BRANCH_PREDICTOR_H

#include <cstdint>
#include <vector>
#include <unordered_map>

// Branch predictor types
enum class PredictorType {
    ALWAYS_TAKEN,
    ALWAYS_NOT_TAKEN,
    ONE_BIT,
    TWO_BIT,
    TWO_LEVEL
};

// Statistics for branch prediction
struct BranchStats {
    uint64_t total_predictions;
    uint64_t correct_predictions;
    uint64_t incorrect_predictions;

    BranchStats() : total_predictions(0), correct_predictions(0), incorrect_predictions(0) {}

    double getAccuracy() const {
        return total_predictions > 0 ?
               static_cast<double>(correct_predictions) / total_predictions : 0.0;
    }

    double getMispredictionRate() const {
        return total_predictions > 0 ?
               static_cast<double>(incorrect_predictions) / total_predictions : 0.0;
    }
};

// Base class for branch predictors
class BranchPredictor {
public:
    virtual ~BranchPredictor() = default;

    // Make a prediction for the given PC
    virtual bool predict(uint32_t pc) = 0;

    // Update predictor with actual outcome
    virtual void update(uint32_t pc, bool taken) = 0;

    // Get statistics
    const BranchStats& getStats() const { return stats; }
    void resetStats() { stats = BranchStats(); }

protected:
    BranchStats stats;
};

// Always taken predictor
class AlwaysTakenPredictor : public BranchPredictor {
public:
    bool predict(uint32_t pc) override;
    void update(uint32_t pc, bool taken) override;
};

// Always not taken predictor
class AlwaysNotTakenPredictor : public BranchPredictor {
public:
    bool predict(uint32_t pc) override;
    void update(uint32_t pc, bool taken) override;
};

// One-bit predictor
class OneBitPredictor : public BranchPredictor {
public:
    OneBitPredictor(int table_size = 256);
    bool predict(uint32_t pc) override;
    void update(uint32_t pc, bool taken) override;

private:
    std::vector<bool> prediction_table;
    int table_size;

    int getIndex(uint32_t pc) const {
        return pc % table_size;
    }
};

// Two-bit saturating counter predictor
class TwoBitPredictor : public BranchPredictor {
public:
    TwoBitPredictor(int table_size = 256);
    bool predict(uint32_t pc) override;
    void update(uint32_t pc, bool taken) override;

private:
    std::vector<uint8_t> prediction_table; // 0=strongly not taken, 1=weakly not taken,
                                           // 2=weakly taken, 3=strongly taken
    int table_size;

    int getIndex(uint32_t pc) const {
        return pc % table_size;
    }
};

// Two-level adaptive predictor
class TwoLevelPredictor : public BranchPredictor {
public:
    TwoLevelPredictor(int history_bits = 4, int table_size = 256);
    bool predict(uint32_t pc) override;
    void update(uint32_t pc, bool taken) override;

private:
    int history_bits;
    int table_size;
    std::unordered_map<uint32_t, uint32_t> branch_history; // PC -> history register
    std::vector<uint8_t> pattern_table; // Pattern history table

    int getPatternIndex(uint32_t pc) {
        uint32_t history = branch_history[pc];
        return (pc ^ history) % table_size;
    }
};

// Factory function to create predictors
BranchPredictor* createPredictor(PredictorType type, int table_size = 256);

#endif // BRANCH_PREDICTOR_H
