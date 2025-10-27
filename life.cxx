/*
 * Sin-Yaw Wang <swang24@scu.edu>
 */
#include <bitset>
#include <stdexcept>
#include "rng.h"
#include "dna.h"
#include "life.h"

namespace csen79 {

// Cross two Life forms to create offspring
// The offspring inherits genetic codes from both parents
Life Life::cross(const Life& other) const {
    Life child;
    
    // For each chromosome
    for (int c = 0; c < NChromo; c++) {
        // For each bit position in the DNA
        for (int i = 0; i < child.dna[c].size(); i++) {
            // Randomly select from parent1 or parent2
            bool bit;
            if (rand_bool()) {
                bit = this->dna[c].getCode(i);
            } else {
                bit = other.dna[c].getCode(i);
            }
            
            // Optional: Add mutation (small chance to flip the bit)
            // Uncomment the following lines to enable mutation
            // if (rand_int(0, 99) < 5) {  // 5% mutation rate
            //     bit = !bit;
            // }
            
            child.dna[c].setCode(i, bit);
        }
    }
    
    // Child's generation is one more than the maximum of parents
    child.generation = (this->generation > other.generation ?
                        this->generation : other.generation) + 1;
    
    return child;
}

// Count how many DNA codes match with the given DNA for chromosome c
const unsigned int Life::dnaMatch(int c, const DNA& other) const {
    if (c < 0 || c >= NChromo) return 0;
    return dna[c].matchDNA(other);
}

}   // namespace csen79
