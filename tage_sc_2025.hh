#ifndef __CPU_PRED_TAGE_SC_2025_HH__
#define __CPU_PRED_TAGE_SC_2025_HH__

#include "cpu/pred/tage_sc_l_64KB.hh"
#include "params/TAGE_SC_2025_TAGE.hh"
#include "params/TAGE_SC_2025.hh"

namespace gem5 {
namespace branch_prediction {

class TAGE_SC_2025_TAGE : public TAGE_SC_L_TAGE_64KB {
  public:
    TAGE_SC_2025_TAGE(const TAGE_SC_2025_TAGEParams &p)
        : TAGE_SC_L_TAGE_64KB(p) {}

  protected:
    // Overrides allocation/replacement with CBP2025 enhancements
    void handleAllocAndUReset(bool alloc, bool taken,
                              TAGEBase::BranchInfo* bi, int nrand) override;

    // Overrides TAGE update with CBP2025 enhancements
    void handleTAGEUpdate(Addr branch_pc, bool taken,
                          TAGEBase::BranchInfo* bi) override;
};

class TAGE_SC_2025 : public TAGE_SC_L_64KB {
  public:
    TAGE_SC_2025(const TAGE_SC_2025Params &p)
        : TAGE_SC_L_64KB(p) {}
};

} // namespace branch_prediction
} // namespace gem5

#endif // __CPU_PRED_TAGE_SC_2025_HH__
