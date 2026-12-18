#pragma once

#include "uincampus/personne.hpp"
#include <string>
#include <string_view>

namespace uin {

class Administratif final : public Personne {
  public:
    Administratif(EtatCivil etatCivil, std::string service, std::string fonction);

    [[nodiscard]] const std::string& service() const { return service_; }
    [[nodiscard]] const std::string& fonction() const { return fonction_; }
    [[nodiscard]] std::string_view statut() const override { return "Personnel administratif"; }

  private:
    std::string service_;
    std::string fonction_;
};

} // namespace uin
