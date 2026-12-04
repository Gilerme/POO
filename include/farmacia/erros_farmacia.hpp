#ifndef FARMACIA_ERROS_FARMACIA_HPP
#define FARMACIA_ERROS_FARMACIA_HPP

#include <stdexcept>
#include <string>

class ErroFarmacia : public std::runtime_error {
public:
    explicit ErroFarmacia(const std::string& mensagem);
};

// Folha 1 (conteudo): a prescricao existe, mas nao atende aos criterios sanitarios
class ErroPrescricaoInvalida final : public ErroFarmacia {
private:
    int codigoMotivo_;

public:
    ErroPrescricaoInvalida(const std::string& detalhe, int codigoMotivo);

    int codigoMotivo() const noexcept;
};

// Folha 2 (acesso/indisponibilidade): o item solicitado nao esta disponivel no estoque
class ErroItemIndisponivel final : public ErroFarmacia {
private:
    int codigoConsulta_;

public:
    ErroItemIndisponivel(const std::string& detalhe, int codigoConsulta);

    int codigoConsulta() const noexcept;
};

#endif