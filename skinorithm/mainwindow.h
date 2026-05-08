#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QCheckBox>
#include <QVector>
#include <QMap>
#include <QString>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

// ── DATA STRUCTURES ──
struct Active {
    QString name;
    QString description;
};

struct Product {
    QString name;
    QString brand;
    int price;
    QString description;
    QString whereToBuy;
};

// ── STYLE CONSTANTS ──
static const QString PINK    = "#E8748A";
static const QString MINT    = "#5BC8A0";
static const QString LILAC   = "#B89FD8";
static const QString YELLOW  = "#F0C060";
static const QString BG      = "#FDF8F5";
static const QString CARD_BG = "#FFFFFF";
static const QString TEXT    = "#2C2025";
static const QString MUTED   = "#9A8890";
static const QString BORDER  = "#EDE0E5";

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void goToStep2();
    void goToStep3();
    void showResults();
    void resetApp();

private:
    // ── PAGES ──
    QStackedWidget* stack;
    QWidget* buildStep1();
    QWidget* buildStep2();
    QWidget* buildStep3();
    QWidget* buildResults();

    // ── HELPERS ──
    QWidget*     makeCard(const QString& title, const QString& subtitle, const QString& accent);
    QFrame*      makeDivider();
    QPushButton* makePrimaryButton(const QString& label);
    QLabel*      makeHeading(const QString& text);
    QLabel*      makeSubtitle(const QString& text);
    void         fadeIn(QWidget* w);
    void         buildResultsContent();

    // ── USER SELECTIONS ──
    QButtonGroup*       skinTypeGroup;
    QVector<QCheckBox*> concernBoxes;
    QButtonGroup*       budgetGroup;

    // ── RESULTS PAGE ──
    QWidget*    resultsPage;
    QVBoxLayout* resultsLayout;
    QScrollArea* resultsScroll;
    QWidget*     resultsContent;
    QVBoxLayout* resultsContentLayout;

    // ── DATA ──
    QMap<QString, QVector<Active>>  activesDB;
    QMap<QString, QVector<Product>> productsDB;
    QMap<QString, QString>          skinTypeTips;
    QVector<QPair<QString,QString>> concernOptions;

    void populateData();
};
