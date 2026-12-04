#include "farmacia/erros_farmacia.hpp"

#include <sstream>

namespace {

std::string montarMensagemPrescricao(const std::string& detalhe, int codigoMotivo) {
    std::ostringstream oss;
    oss << "Prescricao invalida [motivo " << codigoMotivo << "]: " << detalhe;
    return oss.str();
}

std::string montarMensagemIndisponivel(const std::string& detalhe, int codigoConsulta) {
    std::ostringstream oss;
    oss << "Item indisponivel [status " << codigoConsulta << "]: " << detalhe;
    return oss.str();
}

}  // namespace

ErroFarmacia::ErroFarmacia(const std::string& mensagem)
    : std::runtime_error(mensagem) {}

ErroPrescricaoInvalida::ErroPrescricaoInvalida(const std::string& detalhe, int codigoMotivo)
    : ErroFarmacia(montarMensagemPrescricao(detalhe, codigoMotivo)),
      codigoMotivo_(codigoMotivo) {}

int ErroPrescricaoInvalida::codigoMotivo() const noexcept {
    return codigoMotivo_;
}

ErroItemIndisponivel::ErroItemIndisponivel(const std::string& detalhe, int codigoConsulta)
    : ErroFarmacia(montarMensagemIndisponivel(detalhe, codigoConsulta)),
      codigoConsulta_(codigoConsulta) {}

int ErroItemIndisponivel::codigoConsulta() const noexcept {
    return codigoConsulta_;
}