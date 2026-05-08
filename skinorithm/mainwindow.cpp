#include "mainwindow.h"
#include <QApplication>
#include <QScreen>
#include <QScrollBar>
#include <QSet>

// ══════════════════════════════════════════════
//   CONSTRUCTOR
// ══════════════════════════════════════════════
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    populateData();

    setWindowTitle("Skinorithm — Egypt");
    setMinimumSize(520, 680);
    resize(560, 740);

    // Center window
    QScreen* screen = QApplication::primaryScreen();
    QRect sg = screen->availableGeometry();
    move((sg.width() - width()) / 2, (sg.height() - height()) / 2);

    // Global stylesheet
    setStyleSheet(QString(R"(
        QMainWindow, QWidget#root {
            background: %1;
        }
        QScrollArea {
            border: none;
            background: transparent;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 6px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: %2;
            border-radius: 3px;
            min-height: 30px;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QCheckBox {
            font-size: 14px;
            color: %3;
            spacing: 10px;
            padding: 10px 14px;
        }
        QCheckBox::indicator {
            width: 20px;
            height: 20px;
            border-radius: 6px;
            border: 2px solid %2;
            background: white;
        }
        QCheckBox::indicator:checked {
            background: %4;
            border-color: %4;
            image: none;
        }
        QCheckBox:hover {
            background: #FFF0F4;
            border-radius: 10px;
        }
    )").arg(BG, BORDER, TEXT, PINK));

    stack = new QStackedWidget(this);
    stack->setObjectName("root");
    stack->addWidget(buildStep1());
    stack->addWidget(buildStep2());
    stack->addWidget(buildStep3());

    // Results page placeholder — built dynamically
    resultsPage = new QWidget();
    resultsPage->setObjectName("root");
    auto* rpl = new QVBoxLayout(resultsPage);
    rpl->setContentsMargins(0,0,0,0);
    resultsScroll = new QScrollArea();
    resultsScroll->setWidgetResizable(true);
    resultsScroll->setFrameShape(QFrame::NoFrame);
    resultsContent = new QWidget();
    resultsContent->setObjectName("root");
    resultsContentLayout = new QVBoxLayout(resultsContent);
    resultsContentLayout->setContentsMargins(32, 32, 32, 48);
    resultsContentLayout->setSpacing(0);
    resultsScroll->setWidget(resultsContent);
    rpl->addWidget(resultsScroll);
    stack->addWidget(resultsPage);

    setCentralWidget(stack);
}

// ══════════════════════════════════════════════
//   DATA
// ══════════════════════════════════════════════
void MainWindow::populateData() {
    concernOptions = {
        {"acne",             "Acne & breakouts"},
        {"hyperpigmentation","Dark spots / hyperpigmentation"},
        {"aging",            "Fine lines & aging"},
        {"dullness",         "Dullness & uneven tone"},
        {"dryness",          "Dryness & dehydration"},
        {"pores",            "Large pores"},
        {"redness",          "Redness & irritation"},
        {"texture",          "Rough texture"},
        {"darkCircles",      "Dark circles"}
    };

    activesDB["acne"] = {
        {"Salicylic Acid (BHA 2%)", "Penetrates pores, dissolves oil. Found in CeraVe SA Cleanser and LRP Effaclar — both at Egyptian pharmacies."},
        {"Niacinamide (10%)",       "Calms redness, controls oil, fades marks. The Ordinary Niacinamide is widely available online in Egypt."}
    };
    activesDB["hyperpigmentation"] = {
        {"Vitamin C (L-Ascorbic Acid)", "Gold standard brightener. Use AM + always follow with SPF — very important in Egypt's sunny climate."},
        {"Alpha Arbutin (2%)",          "Gentle dark spot corrector. Safe for all skin tones. The Ordinary version available in Egypt."},
        {"Azelaic Acid (10-20%)",       "Anti-inflammatory + brightening. Good for sun damage. Available online in Egypt."}
    };
    activesDB["aging"] = {
        {"Retinol / Retinoids", "Most studied anti-aging active. PM only. Start with The Ordinary 0.5% available in Egypt."},
        {"Peptides",            "Stimulate collagen production. The Ordinary Argireline available online in Egypt."}
    };
    activesDB["dullness"] = {
        {"AHAs (Glycolic / Lactic)", "Resurface skin and reveal brightness. The Ordinary Glycolic 7% is a top seller in Egypt."},
        {"Vitamin C",                "Instantly brightens. Garnier Vitamin C serum is affordable and everywhere in Egypt."}
    };
    activesDB["dryness"] = {
        {"Hyaluronic Acid", "Attracts moisture. Apply on damp skin. The Ordinary HA 2%+B5 available online in Egypt."},
        {"Ceramides",       "Restore skin barrier. CeraVe is rich in ceramides and at every pharmacy in Egypt."}
    };
    activesDB["pores"] = {
        {"Salicylic Acid (BHA)", "Clears inside pore lining. Found in CeraVe SA and LRP Effaclar at Egyptian pharmacies."},
        {"Niacinamide (10%)",    "Tightens skin and reduces pore appearance. Egypt's most popular serum right now."}
    };
    activesDB["redness"] = {
        {"Centella Asiatica (Cica)", "Soothing botanical. Found in LRP Cicaplast Baume B5 — at most pharmacies in Egypt."},
        {"Azelaic Acid",             "Anti-redness and anti-inflammatory. Rosacea-friendly. Available online in Egypt."}
    };
    activesDB["texture"] = {
        {"AHAs (Glycolic Acid 10%)", "Best for smoothing texture. The Ordinary AHA 30%+BHA 2% peel — use 1x/week."},
        {"Lactic Acid",              "Gentler AHA. The Ordinary Lactic Acid 10% available online in Egypt."}
    };
    activesDB["darkCircles"] = {
        {"Caffeine (5% Eye Serum)", "Reduces puffiness and dark circles. The Ordinary Caffeine Solution available online."},
        {"Vitamin K Oxide",         "Neutralizes under-eye discoloration. Look for eye creams containing this at pharmacies."}
    };

    productsDB["acne"] = {
        {"CeraVe Blemish Control Cleanser",  "CeraVe",         650,  "2% salicylic acid + niacinamide.",          "Pharmacy / Amazon.eg / Feel22"},
        {"La Roche-Posay Effaclar Duo+",     "La Roche-Posay", 980,  "Targets spots + prevents new ones.",        "Bloom Pharmacy / Feel22 / Amazon.eg"},
        {"Bioderma Sebium Pore Refiner",     "Bioderma",       750,  "Mattifies and tightens pores.",             "Pharmacy / Carrefour / Noon.com"},
        {"Vichy Normaderm Phytosolution",    "Vichy",          1100, "Daily moisturizer for acne-prone skin.",    "Pharmacy / Amazon.eg"}
    };
    productsDB["hyperpigmentation"] = {
        {"Garnier Bright Complete Serum",     "Garnier",        280,  "Vitamin C serum. At any Carrefour.",        "Carrefour / Pharmacy / Noon.com"},
        {"The Ordinary Alpha Arbutin 2%",     "The Ordinary",   450,  "Gentle dark spot corrector.",               "Ramfa Beauty / Feel22 / Noon.com"},
        {"The Ordinary Niacinamide 10%+Zinc", "The Ordinary",   650,  "Fades marks + controls oil.",               "Ramfa Beauty / Feel22 / Amazon.eg"},
        {"La Roche-Posay Mela B3 Serum",      "La Roche-Posay", 1820, "Niacinamide-powered brightening serum.",    "Bloom Pharmacy / Feel22"}
    };
    productsDB["aging"] = {
        {"The Ordinary Retinol 0.5%",        "The Ordinary",   600,  "Entry-level retinol. Best seller.",         "Ramfa Beauty / Feel22 / Noon.com"},
        {"The Ordinary Argireline 10%",      "The Ordinary",   550,  "Peptide solution for expression lines.",    "Ramfa Beauty / Feel22"},
        {"Olay Regenerist Micro-Sculpting",  "Olay",           850,  "Anti-aging moisturizer.",                   "Carrefour / Pharmacy / Amazon.eg"},
        {"La Roche-Posay Retinol B3 Serum",  "La Roche-Posay", 1500, "Gentle retinol for sensitive skin.",        "Bloom Pharmacy / Feel22 / Amazon.eg"}
    };
    productsDB["dullness"] = {
        {"Garnier Vitamin C Glow Serum",          "Garnier",      320, "Daily brightening serum.",                  "Carrefour / Pharmacy / Noon.com"},
        {"The Ordinary Glycolic Acid 7%",         "The Ordinary", 480, "Toning AHA exfoliant.",                     "Ramfa Beauty / Feel22 / Noon.com"},
        {"The Ordinary AHA 30% + BHA 2% Peel",   "The Ordinary", 550, "Weekly peel. Transforms skin texture.",     "Ramfa Beauty / Feel22 / Amazon.eg"}
    };
    productsDB["dryness"] = {
        {"The Ordinary Hyaluronic Acid 2%+B5", "The Ordinary", 500, "Hydrating serum. Best seller online.",       "Ramfa Beauty / Feel22 / Noon.com"},
        {"Neutrogena Hydro Boost Gel Cream",   "Neutrogena",   650, "Lightweight HA gel.",                        "Carrefour / Pharmacy / Amazon.eg"},
        {"CeraVe Moisturizing Cream",          "CeraVe",       750, "Ceramides + HA. Holy grail.",                "Pharmacy / Amazon.eg / Feel22"},
        {"Bioderma Atoderm Intensive Balm",    "Bioderma",     900, "Deep barrier repair.",                       "Pharmacy / Carrefour"}
    };
    productsDB["pores"] = {
        {"The Ordinary Niacinamide 10%+Zinc", "The Ordinary",   650, "Minimizes pores + controls oil.",           "Ramfa Beauty / Feel22 / Amazon.eg"},
        {"Bioderma Sebium Pore Refiner",      "Bioderma",       750, "Visibly reduces pore size.",                "Pharmacy / Carrefour / Noon.com"},
        {"La Roche-Posay Effaclar Mat",       "La Roche-Posay", 880, "Mattifying moisturizer, tightens pores.",   "Bloom Pharmacy / Feel22 / Amazon.eg"}
    };
    productsDB["redness"] = {
        {"Avene Thermal Spring Water Spray",  "Avene",          580, "Instantly calms redness.",                  "Pharmacy / Amazon.eg"},
        {"Bioderma Sensibio H2O Micellar",    "Bioderma",       680, "Calming micellar water for sensitive skin.","Carrefour / Pharmacy / Amazon.eg"},
        {"CeraVe Hydrating Cleanser",         "CeraVe",         620, "Gentle non-foaming cleanser.",              "Pharmacy / Amazon.eg / Feel22"},
        {"La Roche-Posay Cicaplast Baume B5", "La Roche-Posay", 820, "Soothing multi-purpose balm.",              "Bloom Pharmacy / Feel22 / Amazon.eg"}
    };
    productsDB["texture"] = {
        {"Neutrogena Rapid Clear Scrub",          "Neutrogena",   420, "Physical + chemical exfoliant.",            "Carrefour / Pharmacy / Amazon.eg"},
        {"The Ordinary Lactic Acid 10%",          "The Ordinary", 480, "Gentle resurfacing acid.",                  "Ramfa Beauty / Feel22 / Amazon.eg"},
        {"The Ordinary AHA 30% + BHA 2% Peel",   "The Ordinary", 550, "Weekly peel for rough texture.",            "Ramfa Beauty / Feel22 / Noon.com"}
    };
    productsDB["darkCircles"] = {
        {"Garnier Bright Complete Eye Cream", "Garnier",        300, "Affordable brightening eye cream.",         "Carrefour / Pharmacy / Noon.com"},
        {"The Ordinary Caffeine Solution 5%", "The Ordinary",   430, "Depuffs and reduces dark circles.",         "Ramfa Beauty / Feel22 / Noon.com"},
        {"La Roche-Posay Hydraphase Eye",     "La Roche-Posay", 950, "Hydrating eye cream.",                      "Bloom Pharmacy / Feel22 / Amazon.eg"}
    };

    skinTypeTips = {
        {"oily",        "Egypt's hot climate makes oily skin extra shiny in summer. Double-cleanse at night, never skip moisturizer. Use gel-based oil-free formulas. Niacinamide is your best friend."},
        {"dry",         "Egypt's dry desert air strips moisture fast. Layer: hydrating toner → serum → rich cream. CeraVe Moisturizing Cream is your pharmacy hero. Drink more water!"},
        {"combination", "T-zone gets extra oily in Egyptian summers. Use BHAs on oily zones and richer creams on dry patches. Niacinamide helps balance the whole face."},
        {"normal",      "Lucky you! Focus on SPF (non-negotiable in Egypt), a gentle cleanser, and moisturizer. Exfoliate 1–2x/week to keep that glow going."},
        {"sensitive",   "Egyptian pollution and sun can trigger flare-ups. Fragrance-free and alcohol-free only. Bioderma Sensibio and CeraVe are your go-tos. Always patch test!"}
    };
}

// ══════════════════════════════════════════════
//   HELPERS
// ══════════════════════════════════════════════
QLabel* MainWindow::makeHeading(const QString& text) {
    auto* l = new QLabel(text);
    l->setStyleSheet(QString("font-size: 22px; font-weight: 700; color: %1; letter-spacing: -0.5px;").arg(TEXT));
    l->setWordWrap(true);
    return l;
}

QLabel* MainWindow::makeSubtitle(const QString& text) {
    auto* l = new QLabel(text);
    l->setStyleSheet(QString("font-size: 14px; color: %1; line-height: 1.5;").arg(MUTED));
    l->setWordWrap(true);
    return l;
}

QPushButton* MainWindow::makePrimaryButton(const QString& label) {
    auto* btn = new QPushButton(label);
    btn->setFixedHeight(52);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QString(R"(
        QPushButton {
            background: %1;
            color: white;
            font-size: 15px;
            font-weight: 600;
            border: none;
            border-radius: 14px;
            padding: 0 32px;
        }
        QPushButton:hover { background: #D45E77; }
        QPushButton:pressed { background: #C04D66; }
    )").arg(PINK));
    return btn;
}

QFrame* MainWindow::makeDivider() {
    auto* f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setStyleSheet(QString("color: %1; background: %1; border: none; height: 1px;").arg(BORDER));
    f->setFixedHeight(1);
    return f;
}

void MainWindow::fadeIn(QWidget* w) {
    auto* effect = new QGraphicsOpacityEffect(w);
    w->setGraphicsEffect(effect);
    auto* anim = new QPropertyAnimation(effect, "opacity", w);
    anim->setDuration(300);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

// ══════════════════════════════════════════════
//   STEP 1 — SKIN TYPE
// ══════════════════════════════════════════════
QWidget* MainWindow::buildStep1() {
    auto* page = new QWidget();
    page->setObjectName("root");
    auto* outer = new QVBoxLayout(page);
    outer->setContentsMargins(32, 40, 32, 32);
    outer->setSpacing(0);

    // Logo / brand
    auto* brand = new QLabel("✦ skinorithm");
    brand->setStyleSheet(QString("font-size: 13px; font-weight: 700; color: %1; letter-spacing: 2px; text-transform: uppercase;").arg(PINK));
    outer->addWidget(brand);
    outer->addSpacing(28);

    outer->addWidget(makeHeading("What's your\nskin type?"));
    outer->addSpacing(6);
    outer->addWidget(makeSubtitle("Step 1 of 3 — we'll tailor everything to you."));
    outer->addSpacing(28);

    skinTypeGroup = new QButtonGroup(this);

    QVector<QPair<QString,QString>> types = {
        {"oily",        "Oily — shiny by midday, prone to breakouts"},
        {"dry",         "Dry — tight, flaky, or rough patches"},
        {"combination", "Combination — oily T-zone + dry cheeks"},
        {"normal",      "Normal — mostly balanced, minimal issues"},
        {"sensitive",   "Sensitive — reactive, easily irritated"}
    };

    QVector<QString> accents = {MINT, LILAC, YELLOW, PINK, "#F4A4B4"};

    for (int i = 0; i < types.size(); i++) {
        auto* btn = new QPushButton(types[i].second);
        btn->setCheckable(true);
        btn->setProperty("skinKey", types[i].first);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(QString(R"(
            QPushButton {
                text-align: left;
                padding: 14px 18px;
                border-radius: 14px;
                border: 1.5px solid %1;
                background: white;
                font-size: 14px;
                color: %2;
                margin-bottom: 8px;
            }
            QPushButton:hover { background: #FFF5F7; border-color: %3; }
            QPushButton:checked { background: #FFF0F4; border-color: %3; font-weight: 600; color: %3; }
        )").arg(BORDER, TEXT, PINK));
        skinTypeGroup->addButton(btn, i);
        outer->addWidget(btn);
    }

    outer->addStretch();

    auto* nextBtn = makePrimaryButton("Continue →");
    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::goToStep2);
    outer->addWidget(nextBtn);

    return page;
}

// ══════════════════════════════════════════════
//   STEP 2 — CONCERNS
// ══════════════════════════════════════════════
QWidget* MainWindow::buildStep2() {
    auto* page = new QWidget();
    page->setObjectName("root");
    auto* outer = new QVBoxLayout(page);
    outer->setContentsMargins(32, 40, 32, 32);
    outer->setSpacing(0);

    auto* brand = new QLabel("✦ skinorithm");
    brand->setStyleSheet(QString("font-size: 13px; font-weight: 700; color: %1; letter-spacing: 2px;").arg(PINK));
    outer->addWidget(brand);
    outer->addSpacing(28);

    outer->addWidget(makeHeading("What are your\nskin concerns?"));
    outer->addSpacing(6);
    outer->addWidget(makeSubtitle("Step 2 of 3 — pick all that apply."));
    outer->addSpacing(24);

    // Scrollable concern list
    auto* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    auto* inner = new QWidget();
    inner->setObjectName("root");
    auto* grid = new QGridLayout(inner);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(8);

    concernBoxes.clear();
    for (int i = 0; i < concernOptions.size(); i++) {
        auto* cb = new QCheckBox(concernOptions[i].second);
        cb->setProperty("concernKey", concernOptions[i].first);
        cb->setStyleSheet(QString(R"(
            QCheckBox {
                font-size: 14px;
                color: %1;
                spacing: 10px;
                padding: 12px 14px;
                border-radius: 12px;
                border: 1.5px solid %2;
                background: white;
            }
            QCheckBox::indicator {
                width: 18px; height: 18px;
                border-radius: 5px;
                border: 2px solid %3;
                background: white;
            }
            QCheckBox::indicator:checked {
                background: %4;
                border-color: %4;
            }
            QCheckBox:checked { background: #FFF0F4; border-color: %4; }
            QCheckBox:hover { background: #FFF8FA; }
        )").arg(TEXT, BORDER, MUTED, PINK));
        concernBoxes.append(cb);
        grid->addWidget(cb, i / 2, i % 2);
    }

    scroll->setWidget(inner);
    outer->addWidget(scroll, 1);
    outer->addSpacing(16);

    auto* nextBtn = makePrimaryButton("Continue →");
    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::goToStep3);
    outer->addWidget(nextBtn);

    return page;
}

// ══════════════════════════════════════════════
//   STEP 3 — BUDGET
// ══════════════════════════════════════════════
QWidget* MainWindow::buildStep3() {
    auto* page = new QWidget();
    page->setObjectName("root");
    auto* outer = new QVBoxLayout(page);
    outer->setContentsMargins(32, 40, 32, 32);
    outer->setSpacing(0);

    auto* brand = new QLabel("✦ skinorithm");
    brand->setStyleSheet(QString("font-size: 13px; font-weight: 700; color: %1; letter-spacing: 2px;").arg(PINK));
    outer->addWidget(brand);
    outer->addSpacing(28);

    outer->addWidget(makeHeading("What's your\nbudget per product?"));
    outer->addSpacing(6);
    outer->addWidget(makeSubtitle("Step 3 of 3 — prices in Egyptian pounds."));
    outer->addSpacing(28);

    budgetGroup = new QButtonGroup(this);

    QVector<QPair<int,QString>> budgets = {
        {400,  "Budget Glow — up to EGP 400"},
        {800,  "Pharmacy Run — up to EGP 800"},
        {1200, "Mid-Range Magic — up to EGP 1,200"},
        {2500, "Luxury Splurge — up to EGP 2,500"}
    };

    QVector<QString> emojis = {"💚", "💊", "✨", "👑"};

    for (int i = 0; i < budgets.size(); i++) {
        auto* btn = new QPushButton(emojis[i] + "  " + budgets[i].second);
        btn->setCheckable(true);
        btn->setProperty("budgetVal", budgets[i].first);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(QString(R"(
            QPushButton {
                text-align: left;
                padding: 16px 18px;
                border-radius: 14px;
                border: 1.5px solid %1;
                background: white;
                font-size: 14px;
                color: %2;
                margin-bottom: 10px;
            }
            QPushButton:hover { background: #FFF5F7; border-color: %3; }
            QPushButton:checked { background: #FFF0F4; border-color: %3; font-weight: 600; color: %3; }
        )").arg(BORDER, TEXT, PINK));
        budgetGroup->addButton(btn, i);
        outer->addWidget(btn);
    }

    outer->addStretch();

    auto* nextBtn = makePrimaryButton("See My Routine →");
    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::showResults);
    outer->addWidget(nextBtn);

    return page;
}

// ══════════════════════════════════════════════
//   NAVIGATION SLOTS
// ══════════════════════════════════════════════
void MainWindow::goToStep2() {
    if (!skinTypeGroup->checkedButton()) return;
    stack->setCurrentIndex(1);
    fadeIn(stack->currentWidget());
}

void MainWindow::goToStep3() {
    bool any = false;
    for (auto* cb : concernBoxes) if (cb->isChecked()) { any = true; break; }
    if (!any) concernBoxes[0]->setChecked(true);
    stack->setCurrentIndex(2);
    fadeIn(stack->currentWidget());
}

void MainWindow::showResults() {
    if (!budgetGroup->checkedButton()) return;
    buildResultsContent();
    stack->setCurrentIndex(3);
    resultsScroll->verticalScrollBar()->setValue(0);
    fadeIn(resultsPage);
}

void MainWindow::resetApp() {
    // Uncheck all
    if (skinTypeGroup->checkedButton())
        skinTypeGroup->checkedButton()->setChecked(false);
    for (auto* cb : concernBoxes) cb->setChecked(false);
    if (budgetGroup->checkedButton())
        budgetGroup->checkedButton()->setChecked(false);
    stack->setCurrentIndex(0);
    fadeIn(stack->currentWidget());
}

// ══════════════════════════════════════════════
//   BUILD RESULTS
// ══════════════════════════════════════════════
void MainWindow::buildResultsContent() {
    // Clear previous results
    QLayoutItem* item;
    while ((item = resultsContentLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    // Gather selections
    QString skinType;
    if (auto* btn = skinTypeGroup->checkedButton())
        skinType = btn->property("skinKey").toString();

    QVector<QString> concerns;
    for (auto* cb : concernBoxes)
        if (cb->isChecked())
            concerns.append(cb->property("concernKey").toString());

    int budget = 400;
    if (auto* btn = budgetGroup->checkedButton())
        budget = btn->property("budgetVal").toInt();

    // ── HEADER ──
    auto* brand = new QLabel("✦ skinorithm");
    brand->setStyleSheet(QString("font-size: 13px; font-weight: 700; color: %1; letter-spacing: 2px;").arg(PINK));
    resultsContentLayout->addWidget(brand);
    resultsContentLayout->addSpacing(16);

    auto* h = makeHeading("Your personalised\nroutine is ready ✓");
    resultsContentLayout->addWidget(h);
    resultsContentLayout->addSpacing(6);

    auto* skinLabel = new QLabel(QString("Skin type: <b>%1</b>  ·  Budget: <b>EGP %2/product</b>")
                                     .arg(skinType).arg(budget));
    skinLabel->setStyleSheet(QString("font-size: 13px; color: %1;").arg(MUTED));
    skinLabel->setTextFormat(Qt::RichText);
    resultsContentLayout->addWidget(skinLabel);
    resultsContentLayout->addSpacing(28);
    resultsContentLayout->addWidget(makeDivider());
    resultsContentLayout->addSpacing(24);

    // ── ACTIVES ──
    auto* activesHead = new QLabel("Recommended actives");
    activesHead->setStyleSheet(QString("font-size: 11px; font-weight: 700; color: %1; letter-spacing: 2px; text-transform: uppercase;").arg(MUTED));
    resultsContentLayout->addWidget(activesHead);
    resultsContentLayout->addSpacing(12);

    QSet<QString> shownActives;
    for (const auto& concern : concerns) {
        if (!activesDB.contains(concern)) continue;
        for (const auto& active : activesDB[concern]) {
            if (shownActives.contains(active.name)) continue;
            shownActives.insert(active.name);

            auto* card = new QFrame();
            card->setStyleSheet(QString(R"(
                QFrame {
                    background: white;
                    border-radius: 14px;
                    border: 1.5px solid %1;
                }
            )").arg(BORDER));
            auto* cl = new QVBoxLayout(card);
            cl->setContentsMargins(16, 14, 16, 14);
            cl->setSpacing(4);

            auto* dot = new QLabel("● " + active.name);
            dot->setStyleSheet(QString("font-size: 14px; font-weight: 600; color: %1; border: none;").arg(MINT));
            auto* desc = new QLabel(active.description);
            desc->setStyleSheet(QString("font-size: 13px; color: %1; line-height: 1.5; border: none;").arg(MUTED));
            desc->setWordWrap(true);

            cl->addWidget(dot);
            cl->addWidget(desc);
            resultsContentLayout->addWidget(card);
            resultsContentLayout->addSpacing(8);
        }
    }

    resultsContentLayout->addSpacing(20);
    resultsContentLayout->addWidget(makeDivider());
    resultsContentLayout->addSpacing(24);

    // ── PRODUCTS ──
    auto* productsHead = new QLabel("Product picks — available in Egypt");
    productsHead->setStyleSheet(QString("font-size: 11px; font-weight: 700; color: %1; letter-spacing: 2px;").arg(MUTED));
    resultsContentLayout->addWidget(productsHead);
    resultsContentLayout->addSpacing(12);

    QSet<QString> shownProducts;
    bool anyFound = false;

    for (const auto& concern : concerns) {
        if (!productsDB.contains(concern)) continue;
        int shown = 0;
        for (const auto& p : productsDB[concern]) {
            if (shown >= 2) break;
            if (p.price <= budget && !shownProducts.contains(p.name)) {
                shownProducts.insert(p.name);
                anyFound = true;
                shown++;

                auto* card = new QFrame();
                card->setStyleSheet(QString(R"(
                    QFrame {
                        background: white;
                        border-radius: 14px;
                        border: 1.5px solid %1;
                    }
                )").arg(BORDER));
                auto* cl = new QVBoxLayout(card);
                cl->setContentsMargins(16, 14, 16, 14);
                cl->setSpacing(4);

                // Top row: name + price badge
                auto* topRow = new QHBoxLayout();
                auto* nameLabel = new QLabel(p.name);
                nameLabel->setStyleSheet(QString("font-size: 14px; font-weight: 600; color: %1; border: none;").arg(TEXT));
                nameLabel->setWordWrap(true);

                auto* priceLabel = new QLabel(QString("EGP %1").arg(p.price));
                priceLabel->setStyleSheet(QString(R"(
                    font-size: 12px; font-weight: 700;
                    color: %1; background: #FFF0F4;
                    padding: 4px 10px; border-radius: 20px; border: none;
                )").arg(PINK));
                priceLabel->setFixedHeight(26);

                topRow->addWidget(nameLabel, 1);
                topRow->addWidget(priceLabel, 0, Qt::AlignTop);
                cl->addLayout(topRow);

                auto* brandLabel = new QLabel(p.brand + " — " + p.description);
                brandLabel->setStyleSheet(QString("font-size: 13px; color: %1; border: none;").arg(MUTED));
                brandLabel->setWordWrap(true);

                auto* whereLabel = new QLabel("📍 " + p.whereToBuy);
                whereLabel->setStyleSheet(QString("font-size: 12px; color: %1; border: none;").arg(YELLOW.left(7)));
                whereLabel->setWordWrap(true);

                cl->addWidget(brandLabel);
                cl->addSpacing(4);
                cl->addWidget(whereLabel);

                resultsContentLayout->addWidget(card);
                resultsContentLayout->addSpacing(8);
            }
        }
    }

    if (!anyFound) {
        auto* noMatch = new QLabel("No products found in this budget — try increasing it a little.");
        noMatch->setStyleSheet(QString("font-size: 14px; color: %1; padding: 16px; background: white; border-radius: 12px; border: 1.5px solid %2;").arg(PINK, BORDER));
        noMatch->setWordWrap(true);
        resultsContentLayout->addWidget(noMatch);
    }

    resultsContentLayout->addSpacing(20);
    resultsContentLayout->addWidget(makeDivider());
    resultsContentLayout->addSpacing(24);

    // ── TIP ──
    auto* tipHead = new QLabel("Pro tip for your skin type");
    tipHead->setStyleSheet(QString("font-size: 11px; font-weight: 700; color: %1; letter-spacing: 2px;").arg(MUTED));
    resultsContentLayout->addWidget(tipHead);
    resultsContentLayout->addSpacing(10);

    auto* tipCard = new QFrame();
    tipCard->setStyleSheet(QString("QFrame { background: #FFF8E7; border-radius: 14px; border: 1.5px solid #F0E0B0; }"));
    auto* tcl = new QVBoxLayout(tipCard);
    tcl->setContentsMargins(16, 14, 16, 14);
    auto* tipText = new QLabel(skinTypeTips.value(skinType, ""));
    tipText->setStyleSheet(QString("font-size: 13px; color: #8A6A20; line-height: 1.6; border: none;"));
    tipText->setWordWrap(true);
    tcl->addWidget(tipText);
    resultsContentLayout->addWidget(tipCard);

    resultsContentLayout->addSpacing(20);
    resultsContentLayout->addWidget(makeDivider());
    resultsContentLayout->addSpacing(20);

    // ── REMINDERS ──
    QVector<QString> reminders = {
        "☀️  SPF every single day — non-negotiable in Egypt.",
        "🧪  Introduce ONE new product at a time, wait 1–2 weeks.",
        "🚫  Never mix retinol + Vitamin C in the same step.",
        "🔬  Patch test all new products before full use.",
        "📅  Be consistent — results take 4–6 weeks to show."
    };
    for (const auto& r : reminders) {
        auto* rl = new QLabel(r);
        rl->setStyleSheet(QString("font-size: 13px; color: %1; padding: 6px 0;").arg(TEXT));
        rl->setWordWrap(true);
        resultsContentLayout->addWidget(rl);
    }

    resultsContentLayout->addSpacing(28);

    // ── START OVER BUTTON ──
    auto* resetBtn = makePrimaryButton("Start Over");
    resetBtn->setStyleSheet(resetBtn->styleSheet().replace(PINK, "#9A8890").replace("#D45E77","#7A6870").replace("#C04D66","#6A5860"));
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::resetApp);
    resultsContentLayout->addWidget(resetBtn);

    resultsContentLayout->addStretch();
}
