#ifndef FARMACIA_GUI_JANELA_FARMACIA_HPP
#define FARMACIA_GUI_JANELA_FARMACIA_HPP

#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>

#include "farmacia/estoque_farmacia.hpp"

class JanelaFarmacia : public QWidget {
    Q_OBJECT

private:
    EstoqueFarmacia estoque_;
    LivroControlados livroSngpc_;

    QListWidget* listaItens_;
    QLineEdit* campoCodigoConsulta_;
    QPushButton* botaoConsultar_;
    QLabel* labelResultadoConsulta_;

    QLineEdit* campoCodigoDispensar_;
    QLineEdit* campoDiasReceita_;
    QCheckBox* checkPossuiReceita_;
    QPushButton* botaoDispensar_;
    QLabel* labelStatusDispensacao_;

    QLabel* labelResumoSetores_;
    QLabel* labelContadores_;

    void carregarDadosIniciais();
    void atualizarPaineis();

private slots:
    void aoSelecionarItem(int linha);
    void aoConsultarPreco();
    void aoDispensarItem();

public:
    explicit JanelaFarmacia(QWidget* parent = nullptr);
    ~JanelaFarmacia() override = default;
};

#endif