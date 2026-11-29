#include "MainWindow.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QDebug>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>
#include <QDialog>
#include <QFormLayout>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QGraphicsSceneMouseEvent>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QChartView>
#include <QLineSeries>
#include <QChart>
#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QStatusBar>    // فقط برای پیام پایین پنجره (اختیاری

#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QFile>
#include <QTextStream>
#include <QVector>
#include <QDebug>
#include <QtCharts>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QLegend>
#include <QtCharts/QLegendMarker>
#include <cmath>
#include <QInputDialog>
#include <QColorDialog>
#include <QFileInfo>
#include <QPen>
#include <QtCharts/QXYSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <QMouseEvent>
#include <QWheelEvent>
#include <limits>

//using namespace QtCharts;



MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    resize(800, 600);
    setWindowTitle("SPICE GUI Simulator");
    statusBar()->show(); // فعال کردن statusBar
    firstCursorSelected = false;
    // Initialize members
    scene = nullptr;
    view = nullptr;
    currentWire = nullptr;
    wireModeActive = false;
    setupMenus();
    setupCanvas();

    // تنظیم میانبرهای صفحه کلید
    new QShortcut(QKeySequence("R"), this, [=](){ addComponent("resistor"); });
    new QShortcut(QKeySequence("C"), this, [=](){ addComponent("capacitor"); });
    new QShortcut(QKeySequence("L"), this, [=](){ addComponent("inductor"); });
    new QShortcut(QKeySequence("V"), this, [=](){ addComponent("vsource"); });
    new QShortcut(QKeySequence("D"), this, [=](){ addComponent("diode"); });
    //new QShortcut(QKeySequence("W"), this, [=](){ addComponent("wire"); });
    // میانبر W برای حالت سیم‌کشی
    new QShortcut(QKeySequence("W"), this, [this](){
        wireModeActive = !wireModeActive;
        if (!wireModeActive && currentWire) {
            scene->removeItem(currentWire);
            delete currentWire;
            currentWire = nullptr;
        }
        statusBar()->showMessage(wireModeActive ? "Wire mode activated" : "Wire mode deactivated");
    });

    new QShortcut(QKeySequence("G"), this, [=](){ addComponent("ground"); });
}

MainWindow::~MainWindow() {}

void MainWindow::setupMenus() {
    QMenu *simMenu = menuBar()->addMenu("Simulation");

    QAction *transientAction = simMenu->addAction("Transient");
    QAction *acSweepAction = simMenu->addAction("AC Sweep");
    QAction *phaseSweepAction = simMenu->addAction("Phase Sweep");
    connect(transientAction, &QAction::triggered, this, &MainWindow::onTransientSimulationTriggered);
    connect(acSweepAction, &QAction::triggered, this, &MainWindow::onACSimulationTriggered);
    connect(phaseSweepAction, &QAction::triggered, this, &MainWindow::onPhaseSimulationTriggered);


    QMenu *libraryMenu = menuBar()->addMenu("Node Library");
    QAction *resistorAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/resistor.png"), "Resistor", this);
    QAction *capacitorAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/capacitor.png"), "Capacitor", this);
    QAction *inductorAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/inductor.png"), "Inductor", this);
    QAction *vsourceAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/vsource.png"), "Voltage Source", this);







    QAction *acVsourceAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/ac_vsource.png"), "AC Voltage Source", this);
    QAction *phaseVsourceAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/phase_vsource.png"), "Phase Voltage Source", this);

    // اضافه به منو
    libraryMenu->addAction(acVsourceAction);
    libraryMenu->addAction(phaseVsourceAction);

    // اتصال اسلات‌ها
    connect(acVsourceAction, &QAction::triggered, this, [=](){ addComponent("ac_vsource"); });
    connect(phaseVsourceAction, &QAction::triggered, this, [=](){ addComponent("phase_vsource"); });














    QAction* wireAction = new QAction("Wire Mode", this);
    wireAction->setCheckable(true);
    connect(wireAction, &QAction::toggled, [this](bool checked) {
        wireModeActive = checked;
        if (!checked && currentWire) {
            scene->removeItem(currentWire);
            delete currentWire;
            currentWire = nullptr;
        }
        statusBar()->showMessage(checked ? "Wire mode: Click to start/end wires" : "");
    });
    QAction *groundAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/ground.png"), "Ground (GND)", this);

    QAction *rotateAction = new QAction("Rotate 90°", this);
    menuBar()->addAction(rotateAction);
    connect(rotateAction, &QAction::triggered, this, &MainWindow::rotateSelectedItem);

    QAction *deleteAction = new QAction("Delete Selected", this);
    menuBar()->addAction(deleteAction);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteSelectedItems);

    QAction* netLabelAction = new QAction("Net Label Mode", this);
    netLabelAction->setCheckable(true);
    connect(netLabelAction, &QAction::toggled, [this](bool checked) {
        netLabelMode = checked;
        statusBar()->showMessage(checked ? "Net Label mode: Click to add net labels" : "");
    });

    // اضافه به منو
    libraryMenu->addAction(netLabelAction);
    libraryMenu->addAction(resistorAction);
    libraryMenu->addAction(capacitorAction);
    libraryMenu->addAction(inductorAction);
    libraryMenu->addAction(vsourceAction);
    libraryMenu->addSeparator();
    libraryMenu->addAction(wireAction);
    libraryMenu->addAction(groundAction);

    // جایگزین کردن بخش Subcircuits موجود با این کد:
    QMenu* subcircuitMenu = libraryMenu->addMenu("Subcircuits");

    QAction* createSubAction = new QAction("Create Subcircuit", this);
    QAction* loadSubAction = new QAction("Load Subcircuit", this);

    subcircuitMenu->addAction(createSubAction);
    subcircuitMenu->addAction(loadSubAction);

    connect(createSubAction, &QAction::triggered, this, &MainWindow::createSubcircuit);
    connect(loadSubAction, &QAction::triggered, this, &MainWindow::loadSubcircuit);

    // بارگذاری خودکار Subcircuit های موجود
    QDir subDir("subcircuits/");
    if (!subDir.exists()) {
        subDir.mkpath(".");
    }
    QStringList subs = subDir.entryList(QStringList() << "*.sub", QDir::Files);
    for (const QString& file : subs) {
        QAction* subAction = new QAction(file, this);
        subcircuitMenu->addAction(subAction);
        connect(subAction, &QAction::triggered, this, [=]() {
            SubCircuit* sub = SubCircuit::loadFromFile("subcircuits/" + file, scene);
            if (sub) {
                scene->addItem(sub);
                components.append(sub);
            }
        });
    }

    connect(resistorAction, &QAction::triggered, this, [=]() { addComponent("resistor"); });
    connect(capacitorAction, &QAction::triggered, this, [=]() { addComponent("capacitor"); });
    connect(inductorAction, &QAction::triggered, this, [=]() { addComponent("inductor"); });
    connect(vsourceAction, &QAction::triggered, this, [=]() { addComponent("vsource"); });
    connect(wireAction, &QAction::triggered, this, [=]() { addComponent("wire"); });
    connect(groundAction, &QAction::triggered, this, [=]() { addComponent("ground"); });

    QAction *addNodeAction = libraryMenu->addAction("Add Node");
    connect(addNodeAction, &QAction::triggered, this, [=](){
        pendingPlaceNode = true;
        statusBar()->showMessage("Click on canvas to place a node…", 3000);
    });

    QAction *diodeAction = new QAction(QIcon("C:/Users/ASUS/CLionProjects/untitled42/resources/diode.png"), "Diode", this);
    libraryMenu->addAction(diodeAction);
    connect(diodeAction, &QAction::triggered, this, [=](){ addComponent("diode"); });


    QMenu *runMenu = menuBar()->addMenu("Run");
    QAction *runSimulationAction = new QAction("Run Simulation", this);
    runMenu->addAction(runSimulationAction);
    connect(runSimulationAction, &QAction::triggered, this, [=]() { openSimulationDialog(); });

    QMenu *fileMenu = menuBar()->addMenu("File");
    QAction *newAction = fileMenu->addAction("New");
    QAction *saveAction = fileMenu->addAction("Save");
    QAction *loadAction = fileMenu->addAction("Load");
    QAction* saveActionsub = new QAction("Save Subcircuit", this);
    connect(saveActionsub, &QAction::triggered, this, &MainWindow::saveSubcircuit);
    fileMenu->addAction(saveActionsub);

    QAction* loadActionsub = new QAction("Load Subcircuit", this);
    connect(loadActionsub, &QAction::triggered, this, &MainWindow::loadSubcircuit);
    QMenu* openRecentMenu = fileMenu->addMenu("Open Recent");

    QDir dir("projects/");
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    QStringList jsonFiles = dir.entryList(QStringList() << "*.json", QDir::Files);
    for (const QString& file : jsonFiles) {
        QAction* recentAction = new QAction(file, this);
        openRecentMenu->addAction(recentAction);
        connect(recentAction, &QAction::triggered, this, [=]() {
            QString fullPath = "projects/" + file;
            loadProjectFromFile(fullPath);
        });
    }

    fileMenu->addAction(loadActionsub);

    connect(newAction, &QAction::triggered, this, [=]() {
    scene->clear();
    components.clear();
    netLabels.clear();
    netConnections.clear();
    // اضافه کردن گرید جدید
    GridItem *grid = new GridItem(2000, 2000, 25);
    scene->addItem(grid);
    grid->setZValue(-1);
});

    connect(saveAction, &QAction::triggered, this, [=]() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Project", "", "JSON Files (*.json)");
    if (fileName.isEmpty()) return;
    saveProjectToFile(fileName);
});

    connect(loadAction, &QAction::triggered, this, [=]() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Project", "", "JSON Files (*.json)");
    if (fileName.isEmpty()) return;
    loadProjectFromFile(fileName);
});






    QMenu *analysisMenu = menuBar()->addMenu("Analysis");
    QMenu *plotMenu = analysisMenu->addMenu("Plot");

QAction *actAddOne   = new QAction("Add Signal From File...", this);
QAction *actAddMulti = new QAction("Add Multiple Signals...", this);
QAction *actChange   = new QAction("Change Series Color...", this);
QAction *actClear    = new QAction("Clear All Signals", this);

plotMenu->addAction(actAddOne);
plotMenu->addAction(actAddMulti);
plotMenu->addSeparator();
plotMenu->addAction(actChange);
plotMenu->addSeparator();
plotMenu->addAction(actClear);

// 1) افزودن یک سیگنال
connect(actAddOne, &QAction::triggered, this, [this]() {
    QString f = QFileDialog::getOpenFileName(this, "Select data file", "", "Text Files (*.txt)");
    if (f.isEmpty()) return;

    auto data = loadSimulationData(f);
    QString name = QFileInfo(f).baseName(); // نام سری = نام فایل
    addSeries(name, data);
});

// 2) افزودن چند سیگنال
connect(actAddMulti, &QAction::triggered, this, [this]() {
    QStringList files = QFileDialog::getOpenFileNames(this, "Select data files", "", "Text Files (*.txt)");
    if (files.isEmpty()) return;

    for (const QString &f : files) {
        auto data = loadSimulationData(f);
        QString name = QFileInfo(f).baseName();
        addSeries(name, data);
    }
});

// 3) تغییر رنگ سری
connect(actChange, &QAction::triggered, this, [this]() {
    if (seriesByName.isEmpty()) {
        QMessageBox::information(this, "Info", "No series to recolor.");
        return;
    }
    bool ok = false;
    QString name = QInputDialog::getItem(this, "Choose Series", "Series:", seriesByName.keys(), 0, false, &ok);
    if (!ok || name.isEmpty()) return;

    auto *s = seriesByName.value(name);
    QColor initial = s ? s->pen().color() : QColor(Qt::black);
    QColor c = QColorDialog::getColor(initial, this, "Pick Color");
    if (!c.isValid()) return;

    changeSeriesColor(name, c);
});

// 4) پاک‌کردن همه سیگنال‌ها
connect(actClear, &QAction::triggered, this, [this]() {
    ensurePlotWindow();
    for (auto *s : seriesByName) {
        chart->removeSeries(s);
        s->deleteLater();
    }
    seriesByName.clear();
    nextColorIndex = 0; // پالت از نو
});












    /*QAction *plotAction = new QAction("Plot Output", this);
    analysisMenu->addAction(plotAction);

    connect(plotAction, &QAction::triggered, this, [this]() {
        QString filePath = QFileDialog::getOpenFileName(
            this,
            "Select Simulation Data File",
            "",
            "Text Files (*.txt)"
        );
        if (!filePath.isEmpty()) {
            auto data = loadSimulationData(filePath);
            plotSignal(data);
        }
    });*/




    // اضافه کردن منوی Subcircuit
    //QMenu* subcircuitMenu = menuBar()->addMenu("Subcircuit");
    //QAction* createSubAction = subcircuitMenu->addAction("Create Subcircuit");
    //QAction* manageSubAction = subcircuitMenu->addAction("Manage Subcircuits");

    //connect(createSubAction, &QAction::triggered, this, &MainWindow::createSubcircuit);
    //connect(manageSubAction, &QAction::triggered, this, &MainWindow::manageSubcircuits);

    QAction* analyzeAction = new QAction("Analyze Circuit", this);
    subcircuitMenu->addAction(analyzeAction);
    connect(analyzeAction, &QAction::triggered, this, &MainWindow::showEquivalentCircuitDialog);

    QAction* createFromAnalysis = new QAction("Create Subcircuit from Analysis", this);
    subcircuitMenu->addAction(createFromAnalysis);
    connect(createFromAnalysis, &QAction::triggered, this, &MainWindow::analyzeCircuitForSubcircuit);




    QMenu* scopeMenu = menuBar()->addMenu("Scope");
    QAction* openScopeAction = new QAction("Open Scope", this);
    scopeMenu->addAction(openScopeAction);

    QMenu *probeMenu = menuBar()->addMenu("Probes");
    QAction *voltageProbeAction = new QAction("Voltage Probe", this);
    QAction *currentProbeAction = new QAction("Current Probe", this);
    QAction *powerProbeAction = new QAction("Power Probe", this);

    probeMenu->addAction(voltageProbeAction);
    probeMenu->addAction(currentProbeAction);
    probeMenu->addAction(powerProbeAction);

    connect(voltageProbeAction, &QAction::triggered, this, [=](){ addProbe(ProbeType::Voltage, 50, 50); });
    connect(currentProbeAction, &QAction::triggered, this, [=](){ addProbe(ProbeType::Current, 100, 50); });
    connect(powerProbeAction, &QAction::triggered, this, [=](){ addProbe(ProbeType::Power, 150, 50); });
}

void MainWindow::setupCanvas() {
    scene = new MyScene(this);
    scene->installEventFilter(this);
    view = new QGraphicsView(scene, this);

    // اضافه کردن گرید
    GridItem *grid = new GridItem(2000, 2000, 25); // اندازه و فاصله خطوط
    scene->addItem(grid);
    grid->setZValue(-1); // زیر همه المان‌ها قرار بگیرد



    // تنظیمات view
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::RubberBandDrag);
    view->setOptimizationFlags(QGraphicsView::DontSavePainterState);
    view->setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);



    setCentralWidget(view);
    connect(scene, &MyScene::doubleClicked, this, &MainWindow::onSceneDoubleClicked);
    scene->setSceneRect(0, 0, 2000, 1000);
    /*addNode(1, QPointF(50, 50));
    addNode(2, QPointF(150, 150));
    addNode(3, QPointF(250, 100));*/

    // اتصال event filter
    scene->installEventFilter(this);
    view->viewport()->installEventFilter(this);

}

void MainWindow::addComponentLabel(Component* comp) {
    QString labelText;
    if (comp->type == "resistor") labelText = "R" + QString::number(components.size());
    else if (comp->type == "capacitor") labelText = "C" + QString::number(components.size());
    else if (comp->type == "inductor") labelText = "L" + QString::number(components.size());
    else if (comp->type == "vsource") labelText = "V" + QString::number(components.size());
    else if (comp->type == "ground") labelText = "GND";
    else labelText = comp->type;

    auto* label = new QGraphicsTextItem(labelText);
    label->setPos(comp->pos().x() + 40, comp->pos().y() + 20);
    scene->addItem(label);
}

void MainWindow::addComponent(const QString &type) {
    // Check if scene exists
    if (!scene) {
        qDebug() << "Scene is not initialized!";
        return;
    }

    Component* comp = nullptr;
    int x = 100, y = 100; // Default position

    try {
        if (type == "resistor") {
            comp = new Resistor(x, y);
        } else if (type == "capacitor") {
            comp = new Capacitor(x, y);
        } else if (type == "inductor") {
            comp = new Inductor(x, y);
        } else if (type == "vsource") {
            comp = new VoltageSource(x, y);

        }
        else if (type == "diode") {
            comp = new Diode(x, y);
        }
        else if (type == "ac_vsource") {        // اضافه کردن این
            comp = new ACVoltageSource(x, y);
        } else if (type == "phase_vsource") {
            // اضافه کردن این
            comp = new PhaseVoltageSource(x, y);
        }
        else if (type == "ground") {
            comp = new Ground(x, y);
        } else {
            qDebug() << "Unknown component type:" << type;
            return;
        }

        if (comp) {
            scene->addItem(comp);
            components.append(comp);
            qDebug() << "Added component:" << type;
        }
    } catch (const std::exception& e) {
        qDebug() << "Error creating component:" << e.what();
        if (comp) delete comp;
    }
}

void MainWindow::addNode(int nodeId, const QPointF &position)
{
    // دایره کوچک (مرکز‌محور) برای نود
    auto *node = new QGraphicsEllipseItem(-5, -5, 10, 10);
    node->setBrush(Qt::blue);
    node->setPen(QPen(Qt::black));

    node->setPos(position);
    node->setZValue(10); // بیاد بالاتر از سیم/آیکون‌ها

    // متادیتا برای تشخیص
    node->setData(0, "node");
    node->setData(1, nodeId);

    // قابلیت انتخاب/جابجایی (اختیاری)
    node->setFlag(QGraphicsItem::ItemIsSelectable);
    node->setFlag(QGraphicsItem::ItemIsMovable);

    scene->addItem(node);

    qDebug() << "✅ Node created. ID =" << nodeId << "pos =" << position;
}



void MainWindow::saveSubcircuit() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Subcircuit", "subcircuits/", "Subcircuits (*.sub)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;

    QTextStream out(&file);
    for (Component* comp : components) {
        out << comp->type << " " << comp->pos().x() << " " << comp->pos().y() << "\n";
    }
    file.close();
}

void MainWindow::loadSubcircuit() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Subcircuit", "subcircuits/", "Subcircuits (*.sub)");
    if (fileName.isEmpty()) return;

    for (Component* comp : components) {
        scene->removeItem(comp);
        delete comp;
    }
    components.clear();

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(" ");
        if (parts.size() >= 3) {
            QString type = parts[0];
            int x = parts[1].toInt();
            int y = parts[2].toInt();

            addComponent(type);
            if (!components.isEmpty()) {
                Component* lastComp = components.last();
                lastComp->setPos(x, y);
            }
        }
    }
    file.close();
}

void MainWindow::rotateSelectedItem() {
    QList<QGraphicsItem*> selectedItems = scene->selectedItems();
    for (QGraphicsItem* item : selectedItems) {
        item->setRotation(item->rotation() + 90);
        item->setTransformOriginPoint(item->boundingRect().center());
    }
}

void MainWindow::deleteSelectedItems() {
    QList<QGraphicsItem*> selectedItems = scene->selectedItems();
    for (QGraphicsItem* item : selectedItems) {
        Component* comp = dynamic_cast<Component*>(item);
        if (comp) {
            components.removeOne(comp);
            scene->removeItem(comp);
            delete comp;
        }
    }
}

/*void MainWindow::loadProjectFromFile(const QString& fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) return;

    QByteArray data = file.readAll();
    file.close();

    scene->clear();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonArray itemsArray = doc.array();

    for (const QJsonValue &val : itemsArray) {
        QJsonObject obj = val.toObject();
        QString type = obj["type"].toString();
        QString iconPath;

        if (type == "resistor") iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/resistor.png";
        else if (type == "capacitor") iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/capacitor.png";
        else if (type == "inductor") iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/inductor.png";
        else if (type == "vsource") iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/vsource.png";
        else continue;

        Component* comp = nullptr;
        if (type == "resistor") comp = new Resistor(0, 0);
        else if (type == "capacitor") comp = new Capacitor(0, 0);
        else if (type == "inductor") comp = new Inductor(0, 0);
        else if (type == "vsource") comp = new VoltageSource(0, 0);

        if (comp) {
            comp->setPos(obj["x"].toDouble(), obj["y"].toDouble());
            comp->setRotation(obj["rotation"].toDouble());
            scene->addItem(comp);
            components.append(comp);
        }
    }
}*/

void MainWindow::loadSubcircuitFromFile(const QString& fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    SubCircuit* sub = SubCircuit::loadFromFile(fileName, scene);
    if (sub) {
        scene->addItem(sub);
        components.append(sub);
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(" ");
        if (parts.size() >= 3) {
            QString type = parts[0];
            int x = parts[1].toInt();
            int y = parts[2].toInt();

            addComponent(type);
            if (!components.isEmpty()) {
                Component* lastComp = components.last();
                lastComp->setPos(x, y);
            }
        }
    }
    file.close();
}

void MainWindow::openSimulationDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Transient Simulation Parameters");

    QFormLayout form(&dialog);

    QDoubleSpinBox *t0Spin = new QDoubleSpinBox(&dialog);
    t0Spin->setRange(0, 1000);
    t0Spin->setDecimals(3);
    t0Spin->setValue(0.0);
    form.addRow("Time to start saving data (t0):", t0Spin);

    QDoubleSpinBox *stopTimeSpin = new QDoubleSpinBox(&dialog);
    stopTimeSpin->setRange(0, 1000);
    stopTimeSpin->setDecimals(3);
    stopTimeSpin->setValue(1.0);
    form.addRow("Stop Time (t):", stopTimeSpin);

    QDoubleSpinBox *maxTimestepSpin = new QDoubleSpinBox(&dialog);
    maxTimestepSpin->setRange(0, 100);
    maxTimestepSpin->setDecimals(4);
    maxTimestepSpin->setValue(0.01);
    form.addRow("Maximum Timestep:", maxTimestepSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                             Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        simulation_t0 = t0Spin->value();
        simulation_stopTime = stopTimeSpin->value();
        simulation_maxTimestep = maxTimestepSpin->value();

        qDebug() << "t0 =" << simulation_t0
                << "Stop Time =" << simulation_stopTime
                << "Max Timestep =" << simulation_maxTimestep;
    }
}

void MainWindow::addProbe(ProbeType type, int x, int y) {
    QString iconPath;

    if (type == ProbeType::Voltage)
        iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/voltage_probe.png";
    else if (type == ProbeType::Current)
        iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/current_probe.png";
    else if (type == ProbeType::Power)
        iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/power_probe.png";

    QPixmap pixmap(iconPath);
    if (pixmap.isNull()) {
        qDebug() << "❌ پروب پیدا نشد:" << iconPath;
        return;
    }

    auto *item = scene->addPixmap(pixmap.scaled(40, 40));
    /*if (item && item->data(0).toString() == "node") {
        int nodeId = item->data(1).toInt();
        qDebug() << "🔵 Node clicked - ID:" << nodeId;
        return;
    }*/

    item->setPos(x, y);
    item->setData(0, static_cast<int>(type));
    item->setFlag(QGraphicsItem::ItemIsMovable);
    item->setFlag(QGraphicsItem::ItemIsSelectable);
}

void MainWindow::onSceneDoubleClicked(const QPointF &pos) {
    qDebug() << "Scene double-clicked at" << pos;

    QList<QGraphicsItem*> itemsAtPos = scene->items(pos);
    if (itemsAtPos.isEmpty()) {
        qDebug() << "No item at clicked position.";
        return;
    }



    QGraphicsItem *clicked = itemsAtPos.first();
    QVariant v = clicked->data(0);
    if (v.isValid()) {
        int typeOrId = v.toInt();
        qDebug() << "Clicked item data(0):" << typeOrId;

        /*auto *series = new QtCharts::QLineSeries();
        const int N = 200;
        for (int i = 0; i < N; ++i) {
            double t = i * 0.01;
            double y = qSin(2.0 * M_PI * 1.0 * t) * qExp(-t*0.5);
            series->append(t, y);
        }

        auto *chart = new QtCharts::QChart();
        chart->addSeries(series);
        chart->createDefaultAxes();
        chart->setTitle("Probe / Node Data (demo)");

        auto *chartView = new QtCharts::QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->resize(800, 400);
        chartView->show();*/
        return;
    }

    qDebug() << "Clicked item has no data(0).";




}

void MainWindow::addProbe(ProbeType type, const QPointF &pos) {
    QString iconPath;
    if (type == ProbeType::Voltage) iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/voltage_probe.png";
    else if (type == ProbeType::Current) iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/current_probe.png";
    else if (type == ProbeType::Power) iconPath = "C:/Users/ASUS/CLionProjects/untitled42/resources/power_probe.png";

    QPixmap pm(iconPath);
    if (pm.isNull()) {
        qDebug() << "Cannot load probe icon:" << iconPath;
        return;
    }
    QGraphicsPixmapItem* item = scene->addPixmap(pm.scaled(32,32));
    item->setPos(pos);
    item->setData(0, static_cast<int>(type));
    item->setFlag(QGraphicsItem::ItemIsMovable);
    item->setFlag(QGraphicsItem::ItemIsSelectable);
}






bool MainWindow::eventFilter(QObject *obj, QEvent *event) {
    // --- 1) Handle Scene Events ---
    // --- Handle Scene Events ---
    if (obj == scene) {
        if (event->type() == QEvent::GraphicsSceneMousePress) {
            QGraphicsSceneMouseEvent* mouseEvent = static_cast<QGraphicsSceneMouseEvent*>(event);
            if (netLabelMode) {
                addNetLabel(mouseEvent->scenePos());
                return true;
            }

            if (isAnalyzingCircuit) {
                QGraphicsItem* item = scene->itemAt(mouseEvent->scenePos(), QTransform());
                if (item && item->data(0).toString() == "node") {
                    selectedTerminals.append(mouseEvent->scenePos());

                    if (selectedTerminals.size() == 2) {
                        // ایجاد تک‌قطبی از تحلیل
                        QString name = QInputDialog::getText(this, "Subcircuit Name", "Enter name:");
                        if (!name.isEmpty()) {
                            SubCircuit* sub = new SubCircuit(selectedTerminals[0].x(), selectedTerminals[0].y(), name);
                            sub->setTerminals(selectedTerminals[0], selectedTerminals[1]);
                            sub->calculateTheveninEquivalent();

                            scene->addItem(sub);
                            components.append(sub);

                            // پنهان کردن المان‌های اصلی
                            for (Component* comp : circuitForAnalysis) {
                                comp->hide();
                            }

                            // ذخیره فایل
                            QString filename = "subcircuits/" + name + ".sub";
                            sub->saveToFile(filename);
                        }

                        isAnalyzingCircuit = false;
                        selectedTerminals.clear();
                        circuitForAnalysis.clear();
                    }
                }
                return true;
            }

            // در eventFilter، بعد از بررسی netLabelMode این کد رو اضافه کنید:
            if (isSelectingTerminals) {
                onTerminalSelected(mouseEvent->scenePos());
                return true;
            }

            if (wireModeActive) {
                if (!currentWire) {
                    // Start new wire
                    currentWire = new QGraphicsLineItem();
                    currentWire->setPen(QPen(Qt::black, 2));
                    wireStartPoint = mouseEvent->scenePos();
                    currentWire->setLine(QLineF(wireStartPoint, wireStartPoint));
                    scene->addItem(currentWire);
                } else {
                    // Finish current wire and start new one immediately
                    QLineF finishedLine = currentWire->line();
                    QGraphicsLineItem* permanentWire = new QGraphicsLineItem(finishedLine);
                    permanentWire->setPen(QPen(Qt::black, 2));
                    permanentWire->setData(0, "wire");
                    scene->addItem(permanentWire);

                    // Start new wire from end point
                    wireStartPoint = finishedLine.p2();
                    currentWire->setLine(QLineF(wireStartPoint, wireStartPoint));
                }
                return true;
            }
        }

        if (event->type() == QEvent::GraphicsSceneMouseMove) {
            QGraphicsSceneMouseEvent* mouseEvent = static_cast<QGraphicsSceneMouseEvent*>(event);

            if (wireModeActive && currentWire) {
                QPointF endPoint = mouseEvent->scenePos();
                // Snap to grid
                qreal x = round(endPoint.x()/25)*25;
                qreal y = round(endPoint.y()/25)*25;
                endPoint = QPointF(x, y);

                // Only horizontal/vertical lines
                QLineF newLine;
                if (qAbs(endPoint.x() - wireStartPoint.x()) > qAbs(endPoint.y() - wireStartPoint.y())) {
                    newLine = QLineF(wireStartPoint.x(), wireStartPoint.y(), endPoint.x(), wireStartPoint.y());
                } else {
                    newLine = QLineF(wireStartPoint.x(), wireStartPoint.y(), wireStartPoint.x(), endPoint.y());
                }

                currentWire->setLine(newLine);
                return true;
            }
        }

        if (event->type() == QEvent::GraphicsSceneMouseRelease) {
            if (wireModeActive && currentWire) {
                // Optional: Add any cleanup if needed
            }
        }
    }



    // --- 1) Handle Chart View Events ---
    if (obj == chartView) {
        // Wheel Event - Zoom
        if (event->type() == QEvent::Wheel) {
            auto *we = static_cast<QWheelEvent*>(event);
            QPointF pos = we->position();
            QPointF scenePos = chartView->mapToScene(pos.toPoint());

            if (!seriesList.isEmpty()) {
                QPointF chartVal = chart->mapToValue(scenePos, seriesList.first());

                bool zoomIn = (we->angleDelta().y() > 0);
                double factor = zoomIn ? 0.9 : 1.1;
                bool onlyX = we->modifiers() & Qt::ShiftModifier;
                bool onlyY = we->modifiers() & Qt::ControlModifier;

                if (axisX && !onlyY) {
                    double left = chartVal.x() - axisX->min();
                    double right = axisX->max() - chartVal.x();
                    axisX->setRange(chartVal.x() - left*factor, chartVal.x() + right*factor);
                }
                if (axisY && !onlyX) {
                    double bottom = chartVal.y() - axisY->min();
                    double top = axisY->max() - chartVal.y();
                    axisY->setRange(chartVal.y() - bottom*factor, chartVal.y() + top*factor);
                }
            }
            return true;
        }

        // MouseButtonPress - Cursor Management
        if (event->type() == QEvent::MouseButtonPress) {
            QMouseEvent *me = static_cast<QMouseEvent*>(event);

            // Convert mouse position to chart coordinates
            QPointF scenePos = chartView->mapToScene(me->pos());
            QPointF chartValue;

            if (!seriesList.isEmpty()) {
                chartValue = chart->mapToValue(scenePos, seriesList.first());
            } else {
                chartValue = chart->mapToValue(scenePos);
            }

            // Visual feedback for cursor position
            if (firstCursorSelected) {
                // Draw temporary line for visual reference
                QPen pen(Qt::red, 1, Qt::DashLine);
                QLineF line(chart->mapToPosition(firstCursorPoint),
                        chart->mapToPosition(chartValue));
                scene->addLine(line, pen);
            }

            if (!firstCursorSelected) {
                // First click - Set first cursor
                firstCursorPoint = chartValue;
                firstCursorSelected = true;

                statusBar()->showMessage(
                    QString("Cursor 1 ➤ X: %1 | Y: %2")
                        .arg(firstCursorPoint.x(), 0, 'f', 4)
                        .arg(firstCursorPoint.y(), 0, 'f', 4),
                    3000);
            }
            else {
                // Second click - Double cursor mode
                QPointF secondCursorPoint = chartValue;
                firstCursorSelected = false;

                // Calculate difference
                QPointF delta = secondCursorPoint - firstCursorPoint;

                // Show in status bar
                statusBar()->showMessage(
                    QString("ΔX: %1 | ΔY: %2 | From (%3, %4) to (%5, %6)")
                        .arg(delta.x(), 0, 'f', 4)
                        .arg(delta.y(), 0, 'f', 4)
                        .arg(firstCursorPoint.x(), 0, 'f', 4)
                        .arg(firstCursorPoint.y(), 0, 'f', 4)
                        .arg(secondCursorPoint.x(), 0, 'f', 4)
                        .arg(secondCursorPoint.y(), 0, 'f', 4),
                    5000);

                // Draw permanent measurement line
                QPen pen(Qt::blue, 1);
                QLineF line(chart->mapToPosition(firstCursorPoint),
                          chart->mapToPosition(secondCursorPoint));
                scene->addLine(line, pen);
            }
            return true;
        }

        // Mouse Move Event - Show current position
        if (event->type() == QEvent::MouseMove) {
            QMouseEvent *me = static_cast<QMouseEvent*>(event);
            QPointF scenePos = chartView->mapToScene(me->pos());
            QPointF chartValue;

            if (!seriesList.isEmpty()) {
                chartValue = chart->mapToValue(scenePos, seriesList.first());
            } else {
                chartValue = chart->mapToValue(scenePos);
            }

            statusBar()->showMessage(
                QString("Current Position ➤ X: %1 | Y: %2")
                    .arg(chartValue.x(), 0, 'f', 4)
                    .arg(chartValue.y(), 0, 'f', 4),
                1000);
            return true;
        }
    }

    // --- 2) Handle Scene Events (Nodes) ---
    if (obj == scene) {
        if (event->type() == QEvent::GraphicsSceneMousePress) {
            auto *me = static_cast<QGraphicsSceneMouseEvent*>(event);
            if (pendingPlaceNode) {
                addNode(nextNodeId++, me->scenePos());
                pendingPlaceNode = false;
                statusBar()->showMessage("Node placed.", 1500);
                return true;
            }
        }

        if (event->type() == QEvent::GraphicsSceneMouseDoubleClick) {
            auto *me = static_cast<QGraphicsSceneMouseEvent*>(event);
            const QPointF sp = me->scenePos();
            QGraphicsItem *item = scene->itemAt(sp, QTransform());
            if (!item) {
                return false;
            }

            Component* comp = dynamic_cast<Component*>(item);
            if (comp) {
                editComponentValue(comp);
                return true;
            }

            if (item->data(0).toString() == "node") {
                int nodeId = item->data(1).toInt();
                statusBar()->showMessage(QString("Node %1").arg(nodeId), 2000);
                return true;
            }

            const QString type = item->data(0).toString();
            if (!type.isEmpty()) {
                statusBar()->showMessage(QString("Component: %1").arg(type), 2000);
                return true;
            }
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

QVector<QPointF> MainWindow::loadSimulationData(const QString &filePath) {
    QVector<QPointF> points;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "❌ Cannot open file:" << filePath;
        return points;
    }

    QTextStream in(&file);
    double t, v;
    while (!in.atEnd()) {
        in >> t >> v;
        points.append(QPointF(t, v));
    }
    file.close();
    return points;
}






void MainWindow::plotSignal(const QVector<QPointF> &points) {
    if (points.isEmpty()) {
        qDebug() << "⚠ No data to plot.";
        return;
    }

    ensurePlotWindow(); // مطمئن شو chart/chartView آماده‌اند

    auto *series = new QLineSeries();
    for (const auto &p : points)
        series->append(p);

    // رنگ‌دهی (از همان پالت قبلی‌ات)
    QPen pen;
    pen.setWidthF(2.0);
    if (!colorPalette.isEmpty()) {
        pen.setColor(colorPalette.at(nextColorIndex % colorPalette.size()));
        nextColorIndex++;
    }
    series->setPen(pen);

    // نام اختیاری
    series->setName(QString("Signal %1").arg(seriesList.size() + 1));

    // به محور‌ها وصل و به لیست اضافه + autoZoom
    attachSeries(series);
}












void MainWindow::ensurePlotWindow() {
    if (plotWindow) {
        if (!plotWindow->isVisible()) plotWindow->show();
        return;
    }
    if (plotWindow && plotWindow->isVisible()) {
        qDebug() << "Plot window already exists";
        return;
    }
    qDebug() << "Creating new plot window...";

    plotWindow = new QMainWindow(this);
    plotWindow->setAttribute(Qt::WA_DeleteOnClose, false); // این خط را اضافه کنید
    plotWindow->setWindowTitle("Plots");

    chart = new QChart();
    chart->setTitle("Simulation Outputs");
    chart->legend()->setVisible(true);      // Legend روشن
    chart->legend()->setAlignment(Qt::AlignBottom);

    chartView = new QChartView(chart, plotWindow);
    chartView->setRenderHint(QPainter::Antialiasing);

    plotWindow->setCentralWidget(chartView);


    // --- Toolbar برای کنترل زوم ---
    auto *tb = new QToolBar("Plot Tools", plotWindow);
    plotWindow->addToolBar(Qt::TopToolBarArea, tb);

    QAction *actAutoZoom = tb->addAction("Auto Zoom");
    QAction *actHIn      = tb->addAction("H+");
    QAction *actHOut     = tb->addAction("H-");
    QAction *actVIn      = tb->addAction("V+");
    QAction *actVOut     = tb->addAction("V-");

    connect(actAutoZoom, &QAction::triggered, this, [this]() {
    qDebug() << "AutoZoom button clicked";
    this->autoZoom();
});
    connect(actHIn,      &QAction::triggered, this, [this]{ scaleAxes(0.9, 1.0);   });
    connect(actHOut,     &QAction::triggered, this, [this]{ scaleAxes(1.1, 1.0);   });
    connect(actVIn,      &QAction::triggered, this, [this]{ scaleAxes(1.0, 0.9);   });
    connect(actVOut,     &QAction::triggered, this, [this]{ scaleAxes(1.0, 1.1);   });




    plotWindow->resize(900, 600);
    plotWindow->show();


    // اجازه‌ی Zoom با درگ (مستطیلی) و دریافت رویدادهای ماوس
    chartView->setRubberBand(QChartView::RectangleRubberBand);
    chartView->setMouseTracking(true);
    chartView->installEventFilter(this); // رویدادهای چارت را در eventFilter می‌گیریم



    // ساخت و افزودن محورهای عددی (یکبار)
    if (!axisX) {
        axisX = new QValueAxis();
        axisX->setTitleText("Time (s)");
        axisX->setRange(0, 10); // محدوده اولیه
        chart->addAxis(axisX, Qt::AlignBottom);
    }
    if (!axisY) {
        axisY = new QValueAxis();
        axisY->setTitleText("Value");
        axisY->setRange(-1, 1); // محدوده اولیه
        chart->addAxis(axisY, Qt::AlignLeft);
    }
    if (!chart->axes(Qt::Horizontal).contains(axisX)) {
        chart->addAxis(axisX, Qt::AlignBottom);
    }
    if (!chart->axes(Qt::Vertical).contains(axisY)) {
        chart->addAxis(axisY, Qt::AlignLeft);
    }

    for (QLineSeries* series : seriesList) {
        if (!series->attachedAxes().contains(axisX)) {
            series->attachAxis(axisX);
        }
        if (!series->attachedAxes().contains(axisY)) {
            series->attachAxis(axisY);
        }
    }

    // پالت رنگ‌های پیش‌فرض
    colorPalette = {
        QColor(Qt::red),
        QColor(Qt::blue),
        QColor(Qt::darkGreen),
        QColor(Qt::magenta),
        QColor(Qt::darkCyan),
        QColor(Qt::darkYellow),
        QColor(Qt::darkRed),
        QColor(Qt::darkBlue),
        QColor(Qt::gray)
    };
    nextColorIndex = 0;

    qDebug() << "Plot window created with axes:"
             << "X:" << axisX << "Y:" << axisY;
}



QColor MainWindow::nextSeriesColor() const {
    if (colorPalette.isEmpty()) return QColor(Qt::black);
    int idx = nextColorIndex % colorPalette.size();
    return colorPalette.at(idx);
}


void MainWindow::addSeries(const QString& name, const QVector<QPointF>& points) {
    qDebug() << "Adding series:" << name << "with" << points.size() << "points";

    ensurePlotWindow();
    if (points.isEmpty()) {
        qDebug() << "Error: No points to add!";
        return;
    }

    // Remove old series if exists
    if (seriesByName.contains(name)) {
        QLineSeries* old = seriesByName.value(name);
        chart->removeSeries(old);
        seriesList.removeAll(old); // این خط را اضافه کنید
        old->deleteLater();
        seriesByName.remove(name);
    }

    QLineSeries* series = new QLineSeries();
    series->setName(name);

    // اضافه کردن نقاط
    for (const auto &p : points) {
        series->append(p);
    }

    // تنظیم رنگ
    QPen pen(nextSeriesColor());
    pen.setWidthF(2.0);
    series->setPen(pen);

    // اضافه کردن به چارت و لیست‌ها
    chart->addSeries(series);
    seriesByName.insert(name, series);
    seriesList.append(series); // این خط حیاتی است

    // اتصال به محورها
    series->attachAxis(axisX);
    series->attachAxis(axisY);

    qDebug() << "Series successfully added. Total series now:" << seriesList.size();

    // Auto Zoom خودکار بعد از اضافه کردن سری
    autoZoom();
}



void MainWindow::updateLegendMarkerStyle(QLineSeries* s) {
    if (!chart || !s) return;
    auto markers = chart->legend()->markers(s);
    for (QLegendMarker *m : markers) {
        // رنگ متن و نمونه‌ی مارکر
        QBrush lb = m->labelBrush();
        lb.setColor(s->pen().color());
        m->setLabelBrush(lb);

        QPen outPen = m->pen();
        outPen.setColor(s->pen().color());
        m->setPen(outPen);

        QBrush br = m->brush();
        br.setColor(s->pen().color());
        m->setBrush(br);

        // کلیک روی legend: نمایش/عدم نمایش سری (پیش‌فرض Qt هست؛ این فقط نمونه‌ است)
        connect(m, &QLegendMarker::clicked, this, [m]() {
            m->series()->setVisible(!m->series()->isVisible());
            m->setVisible(true); // مارکر خودش مخفی نشه
        });
    }
}




void MainWindow::changeSeriesColor(const QString& name, const QColor& color) {
    auto *s = seriesByName.value(name, nullptr);
    if (!s || !color.isValid()) return;

    QPen p = s->pen();
    p.setColor(color);
    s->setPen(p);
    updateLegendMarkerStyle(s);
}







void MainWindow::attachSeries(QLineSeries* s) {
    ensurePlotWindow();

    if (!chart || !s) {
        qDebug() << "Cannot attach null series or chart";
        return;
    }

    // Attach series to axes
    chart->addSeries(s);
    s->attachAxis(axisX);
    s->attachAxis(axisY);

    seriesList.append(s);

    // Force update
    chart->update();
    autoZoom(); // Call auto zoom after adding
}

void MainWindow::autoZoom() {
    qDebug() << "=== Starting AutoZoom ===";

    try {
        qDebug() << "Checking prerequisites...";
        if (!chart) {
            qDebug() << "Error: Chart is null!";
            return;
        }
        if (seriesList.isEmpty()) {
            qDebug() << "Error: No series available!";
            return;
        }
        if (!axisX || !axisY) {
            qDebug() << "Error: Axes not initialized!";
            return;
        }

        qDebug() << "Calculating data ranges...";
        double minX = std::numeric_limits<double>::max();
        double maxX = -std::numeric_limits<double>::max();
        double minY = minX;
        double maxY = -minX;

        for (QLineSeries* series : seriesList) {
            qDebug() << "Processing series:" << series->name();
            const auto points = series->points();
            qDebug() << "Points count:" << points.count();

            for (const QPointF& point : points) {
                minX = qMin(minX, point.x());
                maxX = qMax(maxX, point.x());
                minY = qMin(minY, point.y());
                maxY = qMax(maxY, point.y());
            }
        }

        qDebug() << "Raw ranges - X:" << minX << "-" << maxX << "Y:" << minY << "-" << maxY;

        // Add 5% padding
        double xMargin = (maxX - minX) * 0.05;
        double yMargin = (maxY - minY) * 0.05;

        qDebug() << "Setting axis ranges...";
        axisX->setRange(minX - xMargin, maxX + xMargin);
        axisY->setRange(minY - yMargin, maxY + yMargin);

        qDebug() << "AutoZoom completed successfully";
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in AutoZoom:" << e.what();
    }
    catch (...) {
        qDebug() << "Unknown exception in AutoZoom!";
    }
}
void MainWindow::scaleAxes(double sx, double sy) {
    if (!axisX || !axisY) return;

    double xCenter = (axisX->max() + axisX->min()) / 2.0;
    double yCenter = (axisY->max() + axisY->min()) / 2.0;

    double xRange = (axisX->max() - axisX->min()) * sx;
    double yRange = (axisY->max() - axisY->min()) * sy;

    axisX->setRange(xCenter - xRange/2, xCenter + xRange/2);
    axisY->setRange(yCenter - yRange/2, yCenter + yRange/2);
}

GridItem::GridItem(qreal w, qreal h, qreal spacing)
    : width(w), height(h), spacing(spacing) {}

QRectF GridItem::boundingRect() const {
    return QRectF(0, 0, width, height);
}

void GridItem::paint(QPainter *painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setPen(QPen(QColor(220, 220, 220), 0.5)); // رنگ خاکستری روشن
    // خطوط عمودی
    for (qreal x = 0; x <= width; x += spacing) {
        painter->drawLine(QLineF(x, 0, x, height));
    }
    // خطوط افقی
    for (qreal y = 0; y <= height; y += spacing) {
        painter->drawLine(QLineF(0, y, width, y));
    }
}





















void MainWindow::startDrawingWire(const QPointF &point) {
    isDrawingWire = true;
    wireStartPoint = point;
    tempWire = new QGraphicsLineItem(QLineF(point, point));
    tempWire->setPen(QPen(Qt::black, 2));
    scene->addItem(tempWire);
}

void MainWindow::continueDrawingWire(const QPointF &point) {
    if (!isDrawingWire || !tempWire) return;

    // فقط خطوط افقی/عمودی
    QPointF endPoint;
    if (qAbs(point.x() - wireStartPoint.x()) > qAbs(point.y() - wireStartPoint.y())) {
        endPoint = QPointF(point.x(), wireStartPoint.y()); // افقی
    } else {
        endPoint = QPointF(wireStartPoint.x(), point.y()); // عمودی
    }

    tempWire->setLine(QLineF(wireStartPoint, endPoint));
}

void MainWindow::finishDrawingWire(const QPointF &point) {
    if (!isDrawingWire || !tempWire) return;

    QLineF finalLine = tempWire->line();
    scene->removeItem(tempWire);
    delete tempWire;

    // ایجاد سیم دائمی
    QGraphicsLineItem *wire = new QGraphicsLineItem(finalLine);
    wire->setPen(QPen(Qt::black, 2));
    wire->setData(0, "wire");
    scene->addItem(wire);

    isDrawingWire = false;
    tempWire = nullptr;
}




void MainWindow::editComponentValue(Component* comp) {
    if (!comp) return;

    if (comp->type == "ac_vsource" || comp->type == "phase_vsource") {
        // دیالوگ مخصوص برای منابع AC
        QDialog dialog(this);
        dialog.setWindowTitle("Edit AC Source Parameters");

        QFormLayout form(&dialog);

        QDoubleSpinBox *amplitudeSpin = new QDoubleSpinBox(&dialog);
        amplitudeSpin->setRange(0.1, 1000);
        amplitudeSpin->setValue(1.0);
        form.addRow("Amplitude (V):", amplitudeSpin);

        QDoubleSpinBox *freqSpin = new QDoubleSpinBox(&dialog);
        freqSpin->setRange(0.1, 1000000);
        freqSpin->setValue(100.0);
        form.addRow("Frequency (Hz):", freqSpin);

        QDoubleSpinBox *phaseSpin = new QDoubleSpinBox(&dialog);
        phaseSpin->setRange(0, 360);
        phaseSpin->setValue(0.0);
        form.addRow("Phase (degrees):", phaseSpin);

        QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
        form.addRow(&buttonBox);

        connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() == QDialog::Accepted) {
            QString newValue = QString("%1V %2Hz %3°")
                              .arg(amplitudeSpin->value())
                              .arg(freqSpin->value())
                              .arg(phaseSpin->value());
            comp->setValue(newValue);
        }
    } else {
        // ویرایش معمولی برای سایر المان‌ها
        bool ok;
        QString newValue = QInputDialog::getText(this, "Edit Component Value",
                                              QString("Value for %1:").arg(comp->name),
                                              QLineEdit::Normal, comp->value, &ok);
        if (ok && !newValue.isEmpty()) {
            comp->setValue(newValue);
        }
    }
}



void MainWindow::addNetLabel(const QPointF& position) {
    bool ok;
    QString netName = QInputDialog::getText(this, "Net Label",
                                          "Enter net name:",
                                          QLineEdit::Normal, "", &ok);
    if (ok && !netName.isEmpty()) {
        NetLabel* netLabel = new NetLabel(netName, position);
        scene->addItem(netLabel);
        netLabels.append(netLabel);

        // اتصال خودکار اگر net label با همین نام وجود دارد
        connectNetLabels();
    }
}

void MainWindow::connectNetLabels() {
    // حذف اتصالات قبلی
    for (auto& connection : netConnections) {
        scene->removeItem(connection);
        delete connection;
    }
    netConnections.clear();

    // ایجاد اتصالات جدید
    QMap<QString, QVector<QPointF>> netPositions;

    // جمع‌آوری موقعیت‌های net labels
    for (NetLabel* netLabel : netLabels) {
        netPositions[netLabel->getNetName()].append(netLabel->scenePos());
    }

    // ایجاد خطوط اتصال برای netهای با بیش از یک label
    for (const auto& netName : netPositions.keys()) {
        const auto& positions = netPositions[netName];
        if (positions.size() > 1) {
            for (int i = 0; i < positions.size() - 1; i++) {
                for (int j = i + 1; j < positions.size(); j++) {
                    QGraphicsLineItem* connection = new QGraphicsLineItem(
                        QLineF(positions[i], positions[j]));
                    connection->setPen(QPen(Qt::green, 1, Qt::DashLine));
                    connection->setZValue(-1);
                    scene->addItem(connection);
                    netConnections.append(connection);
                }
            }
        }
    }
}


















// بعد از پیاده‌سازی کلاس Ground، SubCircuit رو اضافه کنید
/*SubCircuit::SubCircuit(int x, int y, const QString& name)
    : Component("subcircuit", x, y, ""), // بدون آیکون - خودمان رسم می‌کنیم
      subcircuitName(name),
      circuitRect(-40, -20, 80, 40) // تعریف مستطیل
{
    setDefaultValue();
    valueLabel->setPlainText(name);
    valueLabel->setPos(-35, -25); // قرار دادن نام بالای مستطیل

    // حذف pixmap از parent class چون خودمان رسم می‌کنیم
    setPixmap(QPixmap());
}*/
SubCircuit::SubCircuit(int x, int y, const QString& name)
    : Component("subcircuit", x, y, ""),
      subcircuitName(name),
      circuitRect(-40, -20, 80, 60)  // ارتفاع بیشتر برای متن‌ها
{
    // حذف labelهای قبلی که باعث تداخل میشن
    if (label) {
        delete label;
        label = nullptr;
    }
    if (valueLabel) {
        delete valueLabel;
        valueLabel = nullptr;
    }

    setPixmap(QPixmap()); // حذف pixmap
    calculateTheveninEquivalent(); // محاسبه مقادیر معادل
}

SubCircuit::~SubCircuit() {
    for (Component* comp : internalComponents) {
        delete comp;
    }
}

QRectF SubCircuit::boundingRect() const {
    return circuitRect;
}

void SubCircuit::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    // ذخیره وضعیت painter
    painter->save();

    // 1. رسم مستطیل اصلی با حاشیه
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(Qt::white);
    painter->drawRect(circuitRect);

    // 2. رسم پورت‌های قرمز
    painter->setPen(QPen(Qt::red, 4));
    painter->setBrush(Qt::red);

    // پورت چپ
    QPointF leftPort(circuitRect.left(), circuitRect.center().y());
    painter->drawEllipse(leftPort, 3, 3);

    // پورت راست
    QPointF rightPort(circuitRect.right(), circuitRect.center().y());
    painter->drawEllipse(rightPort, 3, 3);

    // 3. نمایش نام تک‌قطبی (آبی - وسط)
    painter->setPen(Qt::blue);
    QFont nameFont("Arial", 10, QFont::Bold);
    painter->setFont(nameFont);

    // موقعیت متن نام - وسط مستطیل
    QRectF nameRect = circuitRect;
    nameRect.setTop(nameRect.top() + 5); // کمی پایین‌تر از بالای مستطیل
    nameRect.setHeight(20);
    painter->drawText(nameRect, Qt::AlignCenter, subcircuitName);

    // 4. نمایش نوع المان (مشکی - پایین)
    painter->setPen(Qt::black);
    QFont typeFont("Arial", 8);
    painter->setFont(typeFont);

    QRectF typeRect = circuitRect;
    typeRect.setTop(nameRect.bottom() + 5); // زیر نام
    typeRect.setHeight(15);
    painter->drawText(typeRect, Qt::AlignCenter, "Subcircuit");

    // 5. نمایش مقادیر معادل (سبز - پایین‌ترین قسمت)
    if (theveninResistance > 0) {
        painter->setPen(Qt::darkGreen);
        QFont valueFont("Arial", 7);
        painter->setFont(valueFont);

        QRectF valueRect = circuitRect;
        valueRect.setTop(typeRect.bottom() + 3);
        valueRect.setHeight(12);

        QString valueText = QString("Vth: %1V | Rth: %2Ω")
                          .arg(theveninVoltage, 0, 'f', 1)
                          .arg(theveninResistance, 0, 'f', 0);
        painter->drawText(valueRect, Qt::AlignCenter, valueText);
    }

    // بازگردانی وضعیت painter
    painter->restore();
}

void SubCircuit::setTerminals(const QPointF& term1, const QPointF& term2) {
    terminals.clear();
    terminals.append(term1);
    terminals.append(term2);
}
void SubCircuit::calculateTheveninEquivalent() {
    // محاسبات ساده شده مدار معادل تونن
    // این بخش نیاز به موتور تحلیل مدار کامل دارد
    theveninVoltage = 5.0; // مقدار نمونه
    theveninResistance = 1000.0; // 1kΩ
}
void SubCircuit::calculateNortonEquivalent() {
    calculateTheveninEquivalent();
    if (theveninResistance != 0) {
        nortonCurrent = theveninVoltage / theveninResistance;
    }
}

QVector<QPointF> SubCircuit::getTerminals() const {
    return terminals;
}


void SubCircuit::saveToFile(const QString& filename) {
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << "SUBCIRCUIT " << subcircuitName << "\n";
        out << "TERMINALS " << terminals[0].x() << " " << terminals[0].y() << " "
                           << terminals[1].x() << " " << terminals[1].y() << "\n";

        // ذخیره پارامترهای مدار معادل
        out << "THEVENIN " << theveninVoltage << " " << theveninResistance << "\n";
        out << "NORTON " << nortonCurrent << "\n";

        file.close();
    }
}

SubCircuit* SubCircuit::loadFromFile(const QString& filename, QGraphicsScene* scene) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return nullptr;

    QTextStream in(&file);
    QString name;
    QVector<QPointF> terms;
    double thVoltage = 0.0, thResistance = 0.0, ntCurrent = 0.0;

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.startsWith("SUBCIRCUIT")) {
            name = line.section(' ', 1);
        } else if (line.startsWith("TERMINALS")) {
            QStringList parts = line.split(' ');
            if (parts.size() >= 5) {
                terms.append(QPointF(parts[1].toDouble(), parts[2].toDouble()));
                terms.append(QPointF(parts[3].toDouble(), parts[4].toDouble()));
            }
        } else if (line.startsWith("THEVENIN")) {
            QStringList parts = line.split(' ');
            if (parts.size() >= 3) {
                thVoltage = parts[1].toDouble();
                thResistance = parts[2].toDouble();
            }
        } else if (line.startsWith("NORTON")) {
            QStringList parts = line.split(' ');
            if (parts.size() >= 2) {
                ntCurrent = parts[1].toDouble();
            }
        }
    }

    SubCircuit* sub = new SubCircuit(terms[0].x(), terms[0].y(), name);
    sub->setTerminals(terms[0], terms[1]);
    sub->theveninVoltage = thVoltage;
    sub->theveninResistance = thResistance;
    sub->nortonCurrent = ntCurrent;

    return sub;
}





void MainWindow::createSubcircuit() {
    QList<QGraphicsItem*> selected = scene->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select components first");
        return;
    }

    // جمع‌آوری کامپوننت‌های انتخاب شده
    selectedForSubcircuit.clear();
    for (QGraphicsItem* item : selected) {
        if (Component* comp = dynamic_cast<Component*>(item)) {
            if (comp->type != "wire") { // سیم‌ها رو شامل نشه
                selectedForSubcircuit.append(comp);
            }
        }
    }

    if (selectedForSubcircuit.size() < 2) {
        QMessageBox::warning(this, "Error", "Select at least 2 components");
        return;
    }

    // درخواست نام
    QString name = QInputDialog::getText(this, "Subcircuit Name",
                                       "Enter name for subcircuit:",
                                       QLineEdit::Normal, "", nullptr);
    if (name.isEmpty()) return;

    // ایجاد Subcircuit جدید
    currentSubcircuit = new SubCircuit(0, 0, name);

    // شروع انتخاب ترمینال‌ها
    isSelectingTerminals = true;
    selectedTerminals.clear();
    statusBar()->showMessage("Select first terminal (click on a connection point)");
}

void MainWindow::onTerminalSelected(const QPointF& point) {
    if (!isSelectingTerminals) return;

    selectedTerminals.append(point);

    if (selectedTerminals.size() == 1) {
        statusBar()->showMessage("Select second terminal");
    } else if (selectedTerminals.size() == 2) {
        finishSubcircuitCreation();
    }
}

void MainWindow::finishSubcircuitCreation() {
    if (!currentSubcircuit || selectedTerminals.size() != 2) return;

    // تنظیم ترمینال‌ها
    currentSubcircuit->setTerminals(selectedTerminals[0], selectedTerminals[1]);

    // اضافه کردن به صحنه
    scene->addItem(currentSubcircuit);
    components.append(currentSubcircuit);

    // پنهان کردن کامپوننت‌های اصلی
    for (Component* comp : selectedForSubcircuit) {
        comp->hide();
    }

    // ذخیره فایل
    QString filename = "subcircuits/" + currentSubcircuit->getSubcircuitName() + ".sub";
    currentSubcircuit->saveToFile(filename);

    // ریست وضعیت
    isSelectingTerminals = false;
    selectedTerminals.clear();
    selectedForSubcircuit.clear();
    currentSubcircuit = nullptr;

    statusBar()->showMessage("Subcircuit created successfully");
}

void MainWindow::cancelSubcircuitCreation() {
    isSelectingTerminals = false;
    selectedTerminals.clear();
    selectedForSubcircuit.clear();
    if (currentSubcircuit) {
        delete currentSubcircuit;
        currentSubcircuit = nullptr;
    }
    statusBar()->showMessage("Subcircuit creation cancelled");
}




void MainWindow::analyzeCircuitForSubcircuit() {
    QList<QGraphicsItem*> selected = scene->selectedItems();
    if (selected.size() < 2) {
        QMessageBox::warning(this, "Error", "Select at least 2 components for analysis");
        return;
    }

    circuitForAnalysis.clear();
    for (QGraphicsItem* item : selected) {
        if (Component* comp = dynamic_cast<Component*>(item)) {
            if (comp->type != "wire" && comp->type != "subcircuit") {
                circuitForAnalysis.append(comp);
            }
        }
    }

    if (circuitForAnalysis.size() < 2) {
        QMessageBox::warning(this, "Error", "Select valid components for analysis");
        return;
    }

    isAnalyzingCircuit = true;
    statusBar()->showMessage("Select two nodes for terminals");
}

void MainWindow::calculateEquivalentCircuit() {
    // اینجا تحلیل مدار واقعی انجام می‌شود
    // برای نمونه، مقادیر ثابت برمی‌گردانیم

    double voltage = 0.0;
    double resistance = 0.0;

    // محاسبات ساده شده
    for (Component* comp : circuitForAnalysis) {
        if (comp->type == "vsource") {
            QString value = comp->value;
            value.replace("V", "");
            voltage = value.toDouble();
        } else if (comp->type == "resistor") {
            QString value = comp->value;
            value.replace("Ω", "").replace("k", "000").replace("M", "000000");
            resistance += value.toDouble();
        }
    }

    // نمایش نتایج
    QMessageBox::information(this, "Equivalent Circuit",
        QString("Thevenin Equivalent:\nVoltage: %1 V\nResistance: %2 Ω\n\nNorton Equivalent:\nCurrent: %3 A")
        .arg(voltage).arg(resistance).arg(voltage/resistance));
}

void MainWindow::showEquivalentCircuitDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Circuit Analysis");

    QVBoxLayout layout(&dialog);
    QLabel label("Calculate equivalent circuit for selected components?", &dialog);
    layout.addWidget(&label);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout.addWidget(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        calculateEquivalentCircuit();
    }
}









void MainWindow::onACSimulationTriggered() {
    QDialog dialog(this);
    dialog.setWindowTitle("AC Sweep Parameters");

    QFormLayout form(&dialog);

    QDoubleSpinBox *startFreqSpin = new QDoubleSpinBox(&dialog);
    startFreqSpin->setRange(0.1, 1e9);
    startFreqSpin->setDecimals(3);
    startFreqSpin->setValue(1.0);
    form.addRow("Start Frequency (rad/s):", startFreqSpin);

    QDoubleSpinBox *stopFreqSpin = new QDoubleSpinBox(&dialog);
    stopFreqSpin->setRange(0.1, 1e9);
    stopFreqSpin->setDecimals(3);
    stopFreqSpin->setValue(1000.0);
    form.addRow("Stop Frequency (rad/s):", stopFreqSpin);

    QSpinBox *stepsSpin = new QSpinBox(&dialog);
    stepsSpin->setRange(10, 1000);
    stepsSpin->setValue(100);
    form.addRow("Number of Steps:", stepsSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        runACSimulation(startFreqSpin->value(), stopFreqSpin->value(), stepsSpin->value());
    }
}

void MainWindow::onPhaseSimulationTriggered() {
    QDialog dialog(this);
    dialog.setWindowTitle("Phase Sweep Parameters");

    QFormLayout form(&dialog);

    QDoubleSpinBox *startPhaseSpin = new QDoubleSpinBox(&dialog);
    startPhaseSpin->setRange(0, 360);
    startPhaseSpin->setDecimals(1);
    startPhaseSpin->setValue(0.0);
    form.addRow("Start Phase (deg):", startPhaseSpin);

    QDoubleSpinBox *stopPhaseSpin = new QDoubleSpinBox(&dialog);
    stopPhaseSpin->setRange(0, 360);
    stopPhaseSpin->setDecimals(1);
    stopPhaseSpin->setValue(360.0);
    form.addRow("Stop Phase (deg):", stopPhaseSpin);

    QDoubleSpinBox *baseFreqSpin = new QDoubleSpinBox(&dialog);
    baseFreqSpin->setRange(0.1, 1e9);
    baseFreqSpin->setDecimals(3);
    baseFreqSpin->setValue(100.0);
    form.addRow("Base Frequency (rad/s):", baseFreqSpin);

    QSpinBox *stepsSpin = new QSpinBox(&dialog);
    stepsSpin->setRange(10, 1000);
    stepsSpin->setValue(100);
    form.addRow("Number of Steps:", stepsSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        runPhaseSimulation(startPhaseSpin->value() * M_PI/180.0,
                           stopPhaseSpin->value() * M_PI/180.0,
                           baseFreqSpin->value(),
                           stepsSpin->value());
    }
}
























void MainWindow::runACSimulation(double startFreq, double stopFreq, int steps) {
    // اینجا باید مدار را برای هر فرکانس شبیه‌سازی کنیم
    // در این مثال ساده، فقط یک منحنی نمونه تولید می‌کنیم
    QVector<QPointF> points;
    double logStart = log10(startFreq);
    double logStop = log10(stopFreq);
    double step = (logStop - logStart) / steps;

    for (int i = 0; i <= steps; ++i) {
        double freq = pow(10, logStart + i * step);
        // محاسبه پاسخ فرکانسی (این فقط یک مثال است)
        double gain = 1.0 / sqrt(1.0 + pow(freq/1000, 2)); // فیلتر low-pass
        points.append(QPointF(freq, gain));
    }

    ensurePlotWindow();
    addSeries("AC Sweep", points);
    chart->setTitle("AC Sweep");
    axisX->setTitleText("Frequency (rad/s)");
    axisY->setTitleText("Gain");
    // تنظیم مقیاس لگاریتمی برای محور X
    axisX->setLabelFormat("%.0e");
    chartView->setRenderHint(QPainter::Antialiasing);
}

void MainWindow::runPhaseSimulation(double startPhase, double stopPhase, double baseFreq, int steps) {
    QVector<QPointF> points;
    double step = (stopPhase - startPhase) / steps;

    for (int i = 0; i <= steps; ++i) {
        double phase = startPhase + i * step;
        // محاسبه پاسخ فازی (این فقط یک مثال است)
        double output = cos(baseFreq * 0.1 + phase);
        points.append(QPointF(phase, output));
    }

    ensurePlotWindow();
    addSeries("Phase Sweep", points);
    chart->setTitle("Phase Sweep");
    axisX->setTitleText("Phase (rad)");
    axisY->setTitleText("Output");
    chartView->setRenderHint(QPainter::Antialiasing);






}




void MainWindow::onTransientSimulationTriggered() {
    // استفاده از همان دیالوگ موجود برای پارامترهای Transient
    openSimulationDialog();

    // بعد از بسته شدن دیالوگ، شبیه‌سازی رو اجرا کن
    if (simulation_t0 >= 0) { // اگر کاربر OK زد
        runTransientSimulation();
    }
}
void MainWindow::runTransientSimulation() {
    // اینجا کد شبیه‌سازی Transient فاز 1 رو فراخوانی کنید
    // برای نمونه، یک داده تستی تولید می‌کنم:

    QVector<QPointF> points;
    const int N = 200;

    for (int i = 0; i < N; ++i) {
        double t = simulation_t0 + i * (simulation_stopTime - simulation_t0) / N;
        // این یک موج سینوسی نمونه است - جایگزین با خروجی واقعی شبیه‌سازی
        double y = 5.0 * sin(2 * M_PI * 1.0 * t) * exp(-t * 0.5);
        points.append(QPointF(t, y));
    }

    // نمایش نتایج در پلات
    ensurePlotWindow();
    addSeries("Transient Response", points);

    // تنظیمات محورها
    chart->setTitle("Transient Analysis");
    axisX->setTitleText("Time (s)");
    axisY->setTitleText("Voltage (V)");

    // Auto zoom برای نمایش کل سیگنال
    autoZoom();

    statusBar()->showMessage("Transient simulation completed", 3000);
}





void MainWindow::saveProjectToFile(const QString &fileName) {
    QJsonArray itemsArray;

    // بررسی تمام آیتم‌های صحنه
    for (QGraphicsItem *item : scene->items()) {
        QJsonObject obj;

        // ذخیره‌سازی موقعیت و چرخش برای همه آیتم‌ها
        obj["x"] = item->pos().x();
        obj["y"] = item->pos().y();
        obj["rotation"] = item->rotation();

        // تشخیص نوع آیتم و ذخیره‌سازی اطلاعات مربوطه
        if (auto *comp = dynamic_cast<Component*>(item)) {
            obj["type"] = comp->type;
            obj["value"] = comp->value;
            obj["name"] = comp->name;
        } else if (item->data(0).toString() == "wire") {
            auto *wire = dynamic_cast<QGraphicsLineItem*>(item);
            obj["type"] = "wire";
            obj["line"] = QJsonArray{ wire->line().x1(), wire->line().y1(), wire->line().x2(), wire->line().y2() };
        } else if (item->data(0).toString() == "node") {
            obj["type"] = "node";
            obj["nodeId"] = item->data(1).toInt();
        } else if (item->data(0).toString() == "netlabel") {
            auto *netLabel = dynamic_cast<NetLabel*>(item);
            obj["type"] = "netlabel";
            obj["netName"] = netLabel->getNetName();
        } else if (dynamic_cast<GridItem*>(item)) {
            obj["type"] = "grid";
            // اگر GridItem پارامترهای خاصی دارد، اینجا ذخیره کنید
        }

        itemsArray.append(obj);
    }

    // ذخیره‌سازی در فایل
    QJsonDocument doc(itemsArray);
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}


void MainWindow::loadProjectFromFile(const QString &fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) return;

    QByteArray data = file.readAll();
    file.close();

    // پاک‌سازی صحنه
    scene->clear();
    components.clear();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonArray itemsArray = doc.array();

    for (const QJsonValue &val : itemsArray) {
        QJsonObject obj = val.toObject();
        QString type = obj["type"].toString();

        if (type == "resistor" || type == "capacitor" || type == "inductor" || type == "vsource" || type == "ac_vsource" || type == "phase_vsource" || type == "ground") {
            // ایجاد المان و تنظیم خصوصیات
            addComponent(type);
            Component *comp = components.last();
            comp->setPos(obj["x"].toDouble(), obj["y"].toDouble());
            comp->setRotation(obj["rotation"].toDouble());
            comp->setValue(obj["value"].toString());
            comp->name = obj["name"].toString();
            comp->updateLabel();
        } else if (type == "wire") {
            // بازسازی سیم
            QJsonArray lineArray = obj["line"].toArray();
            QLineF line(lineArray[0].toDouble(), lineArray[1].toDouble(), lineArray[2].toDouble(), lineArray[3].toDouble());
            QGraphicsLineItem *wire = new QGraphicsLineItem(line);
            wire->setPen(QPen(Qt::black, 2));
            wire->setData(0, "wire");
            scene->addItem(wire);
        } else if (type == "node") {
            // بازسازی نود
            addNode(obj["nodeId"].toInt(), QPointF(obj["x"].toDouble(), obj["y"].toDouble()));
        } else if (type == "netlabel") {
            // بازسازی برچسب نت
            NetLabel *netLabel = new NetLabel(obj["netName"].toString(), QPointF(obj["x"].toDouble(), obj["y"].toDouble()));
            scene->addItem(netLabel);
            netLabels.append(netLabel);
        } else if (type == "grid") {
            // بازسازی گرید (اگر پارامterهای خاصی دارد، اینجا بارگذاری کنید)
            GridItem *grid = new GridItem(2000, 2000, 25);
            scene->addItem(grid);
            grid->setZValue(-1);
        }
    }

    // اتصال مجدد برچسب‌های نت
    connectNetLabels();
}
