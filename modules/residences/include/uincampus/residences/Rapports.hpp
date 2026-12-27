#pragma once

#include "uincampus/residences/PersistanceCsv.hpp"

#include <vector>

namespace uin::residences {

void afficherRapportOccupation(const std::vector<EnregistrementChambre>& chambres);

void afficherRapportImpayes(const std::vector<EnregistrementLoyer>& loyers);

} // namespace uin::residences