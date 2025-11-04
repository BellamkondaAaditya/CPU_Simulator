#include "branch_predictor.h"

// Always Taken Predictor
bool AlwaysTakenPredictor::predict(uint32_t pc) {
    stats.total_predictions++;
    return true;
}

void AlwaysTakenPredictor::update(uint32_t pc, bool taken) {
    if (taken) {
        stats.correct_predictions++;
    } else {
        stats.incorrect_predictions++;
    }
}

// Always Not Taken Predictor
bool AlwaysNotTakenPredictor::predict(uint32_t pc) {
    stats.total_predictions++;
    return false;
}

void AlwaysNotTakenPredictor::update(uint32_t pc, bool taken) {
    if (!taken) {
        stats.correct_predictions++;
    } else {
        stats.incorrect_predictions++;
    }
}

// One-Bit Predictor
OneBitPredictor::OneBitPredictor(int table_size)
    : table_size(table_size) {
    prediction_table.resize(table_size, false); // Initialize to not taken
}

bool OneBitPredictor::predict(uint32_t pc) {
    stats.total_predictions++;
    int index = getIndex(pc);
    return prediction_table[index];
}

void OneBitPredictor::update(uint32_t pc, bool taken) {
    int index = getIndex(pc);
    bool prediction = prediction_table[index];

    if (prediction == taken) {
        stats.correct_predictions++;
    } else {
        stats.incorrect_predictions++;
    }

    // Update prediction
    prediction_table[index] = taken;
}

// Two-Bit Predictor
TwoBitPredictor::TwoBitPredictor(int table_size)
    : table_size(table_size) {
    prediction_table.resize(table_size, 1); // Initialize to weakly not taken
}

bool TwoBitPredictor::predict(uint32_t pc) {
    stats.total_predictions++;
    int index = getIndex(pc);
    return prediction_table[index] >= 2; // Taken if >= 2
}

void TwoBitPredictor::update(uint32_t pc, bool taken) {
    int index = getIndex(pc);
    uint8_t& counter = prediction_table[index];
    bool prediction = (counter >= 2);

    if (prediction == taken) {
        stats.correct_predictions++;
    } else {
        stats.incorrect_predictions++;
    }

    // Update saturating counter
    if (taken) {
        if (counter < 3) counter++;
    } else {
        if (counter > 0) counter--;
    }
}

// Two-Level Adaptive Predictor
TwoLevelPredictor::TwoLevelPredictor(int history_bits, int table_size)
    : history_bits(history_bits), table_size(table_size) {
    pattern_table.resize(table_size, 1); // Initialize to weakly not taken
}

bool TwoLevelPredictor::predict(uint32_t pc) {
    stats.total_predictions++;
    int pattern_index = getPatternIndex(pc);
    return pattern_table[pattern_index] >= 2; // Taken if >= 2
}

void TwoLevelPredictor::update(uint32_t pc, bool taken) {
    int pattern_index = getPatternIndex(pc);
    uint8_t& counter = pattern_table[pattern_index];
    bool prediction = (counter >= 2);

    if (prediction == taken) {
        stats.correct_predictions++;
    } else {
        stats.incorrect_predictions++;
    }

    // Update saturating counter
    if (taken) {
        if (counter < 3) counter++;
    } else {
        if (counter > 0) counter--;
    }

    // Update branch history
    uint32_t& history = branch_history[pc];
    history = ((history << 1) | (taken ? 1 : 0)) & ((1 << history_bits) - 1);
}

// Factory function
BranchPredictor* createPredictor(PredictorType type, int table_size) {
    switch (type) {
        case PredictorType::ALWAYS_TAKEN:
            return new AlwaysTakenPredictor();

        case PredictorType::ALWAYS_NOT_TAKEN:
            return new AlwaysNotTakenPredictor();

        case PredictorType::ONE_BIT:
            return new OneBitPredictor(table_size);

        case PredictorType::TWO_BIT:
            return new TwoBitPredictor(table_size);

        case PredictorType::TWO_LEVEL:
            return new TwoLevelPredictor(4, table_size);

        default:
            return new TwoBitPredictor(table_size);
    }
}
