/*
 * Sin-Yaw Wang <swang24@scu.edu>
 */
#include <bitset>
#include "rng.h"
#include "dna.h"

namespace csen79 {

// Constructor: initialize with provided value, masked to nCode bits
DNA::DNA(unsigned int v) {
    codes = static_cast<Gene>(v & mask);
}

// Get the bit at position i (0-indexed from LSB)
bool DNA::getCode(const int i) const {
    if (i < 0 || i >= nCode) return false;
    return (codes >> i) & 1;
}

// Set the bit at position i to value v
void DNA::setCode(const int i, bool v) {
    if (i < 0 || i >= nCode) return;
    if (v) {
        // Set bit i to 1
        codes |= (1 << i);
    } else {
        // Set bit i to 0
        codes &= ~(1 << i);
    }
}

// Return the total number of bits (length of DNA)
size_t DNA::size() const {
    return nCode;
}

// Count the number of 1-bits in the DNA
size_t DNA::count() const {
    std::bitset<nCode> bits(codes);
    return bits.count();
}

// Count how many bits match between this DNA and another
// Counts positions where BOTH DNAs have 1-bits (matching favored traits)
unsigned int DNA::matchDNA(const DNA& other) const {
    Gene bothOnes = codes & other.codes;
    std::bitset<nCode> matchBits(bothOnes);
    return static_cast<unsigned int>(matchBits.count());
}

}   // namespace csen79
