#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QList>
#include <QString>
#include <QDebug>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QGraphicsSceneMouseEvent>
#include <QEvent>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QLegendMarker>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QAbstractSeries>


class GridItem : public QGraphicsItem {
public:
    GridItem(qreal width, qreal height, qreal spacing = 20.0);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal width, height;
    qreal spacing;
};

class MyScene : public QGraphicsScene {
    Q_OBJECT
public:
    using QGraphicsScene::QGraphicsScene;

signals:
    void doubleClicked(const QPointF &scenePos);

protected:
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override {
        if (event) {
            emit doubleClicked(event->scenePos());
        }
        QGraphicsScene::mouseDoubleClickEvent(event);
    }
};




enum class ProbeType {
    Voltage,
    Current,
    Power
};


class Component : public QGraphicsPixmapItem {
public:
    QString type;
    QString name;
    QString value; // مقدار المان (مثلاً "2Ω", "10μF", etc.)
    QGraphicsTextItem* label;
    QGraphicsTextItem* valueLabel; // لیبل برای نمایش مقدار
    bool isSelectedForWire = false;

    Component(const QString& type, int x, int y, const QString& iconPath) : type(type) {
        try {
            QPixmap pix(iconPath);
            if (!pix.isNull()) {
                setPixmap(pix.scaled(50, 50, Qt::KeepAspectRatio));
            } else {
                // Create a default rectangle if image fails to load
                QPixmap defaultPix(50, 50);
                defaultPix.fill(Qt::lightGray);
                setPixmap(defaultPix);
                qDebug() << "Failed to load icon for:" << type;
            }

            setPos(x, y);
            setFlags(QGraphicsItem::ItemIsMovable |
                    QGraphicsItem::ItemIsSelectable |
                    QGraphicsItem::ItemSendsGeometryChanges);
            setData(0, type);

            // Create label
            label = new QGraphicsTextItem(this);
            updateLabel();
            label->setPos(10, -15);
            label->setDefaultTextColor(Qt::black);
        } catch (...) {
            qDebug() << "Exception in Component constructor";
        }
        // ایجاد لیبل مقدار
        valueLabel = new QGraphicsTextItem(this);
        valueLabel->setPos(10, 40); // زیر المان
        valueLabel->setDefaultTextColor(Qt::darkBlue);
        setDefaultValue(); // مقدار پیش‌فرض
    }
    void setDefaultValue() {
        if (type == "resistor") value = "1kΩ";
        else if (type == "capacitor") value = "100nF";
        else if (type == "inductor") value = "10mH";
        else if (type == "vsource") value = "5V";
        else if (type == "diode") value = "1N4148";
        else if (type == "ground") value = "GND";
        else value = "";

        valueLabel->setPlainText(value);
    }
    void setValue(const QString& newValue) {
        value = newValue;
        valueLabel->setPlainText(value);
    }

    void updateLabel() {

        static int componentCounterR = 1;
        static int componentCounterC = 1;
        static int componentCounterL = 1;
        static int componentCounterV = 1;

    if (type == "resistor") {
        name = "R" + QString::number(componentCounterR);
        componentCounterR++;
    }
    else if (type == "capacitor") {
        name = "C" + QString::number(componentCounterC);
        componentCounterC++;
    }
    else if (type == "inductor") {
        name = "L" + QString::number(componentCounterL);
        componentCounterL++;
    }
    else if (type == "vsource") {
        name = "V" + QString::number(componentCounterV);
        componentCounterV++;
    }
    else if (type == "ground") name = "GND";
    else name = type;

    label->setPlainText(name);
}

    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override {
        if (change == ItemPositionHasChanged) {
            // Snap to grid (25x25)
            QPointF newPos = value.toPointF();
            qreal x = round(newPos.x()/25)*25;
            qreal y = round(newPos.y()/25)*25;
            return QPointF(x, y);
        }
        return QGraphicsPixmapItem::itemChange(change, value);
    }

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        if (event->modifiers() & Qt::ControlModifier) {
            isSelectedForWire = !isSelectedForWire;
            setSelected(isSelectedForWire);
            update();
        } else {
            QGraphicsPixmapItem::mousePressEvent(event);
        }
    }

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override {
        QGraphicsPixmapItem::paint(painter, option, widget);
        if (isSelectedForWire) {
            painter->setPen(QPen(Qt::red, 2, Qt::DashLine));
            painter->drawRect(boundingRect());
        }
    }
};






class SubCircuit : public Component {
public:
    SubCircuit(int x, int y, const QString& name);
    ~SubCircuit();

    void setTerminals(const QPointF& term1, const QPointF& term2);
    QVector<QPointF> getTerminals() const;

    void saveToFile(const QString& filename);
    static SubCircuit* loadFromFile(const QString& filename, QGraphicsScene* scene);

    QString getSubcircuitName() const { return subcircuitName; }

    // مدار معادل
    void calculateTheveninEquivalent();
    void calculateNortonEquivalent();
    double getTheveninVoltage() const { return theveninVoltage; }
    double getTheveninResistance() const { return theveninResistance; }
    double getNortonCurrent() const { return nortonCurrent; }

    // رسم مستطیل و پورت‌ها
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QVector<QPointF> terminals;
    QString subcircuitName;

    // پارامترهای مدار معادل
    double theveninVoltage = 0.0;
    double theveninResistance = 0.0;
    double nortonCurrent = 0.0;

    // المان‌های داخلی
    QList<Component*> internalComponents;
    // مستطیل برای نمایش
    QRectF circuitRect;
};





















class NetLabel : public QGraphicsTextItem {
public:
    NetLabel(const QString& name, const QPointF& position, QGraphicsItem* parent = nullptr)
        : QGraphicsTextItem(name, parent), netName(name) {
        setPos(position);
        setDefaultTextColor(Qt::darkGreen);
        setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable);
        setData(0, "netlabel");
        setData(1, name);
    }

    QString getNetName() const { return netName; }

private:
    QString netName;
};

class Resistor : public Component {
public:
    Resistor(int x, int y) : Component("resistor", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/resistor.png") {}
};

class Capacitor : public Component {
public:
    Capacitor(int x, int y) : Component("capacitor", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/capacitor.png") {}
};

class Inductor : public Component {
public:
    Inductor(int x, int y) : Component("inductor", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/inductor.png") {}
};

class VoltageSource : public Component {
public:
    VoltageSource(int x, int y) : Component("vsource", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/vsource.png") {}
};

// بعد از کلاس VoltageSource اینها را اضافه کنید
class ACVoltageSource : public Component {
public:
    ACVoltageSource(int x, int y) : Component("ac_vsource", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/ac_vsource.png") {
        setDefaultValue();
    }

    void setDefaultValue()  {
        value = "1V 100Hz 0°"; // مقدار پیش‌فرض: دامنه، فرکانس، فاز
        valueLabel->setPlainText(value);
    }
};

class PhaseVoltageSource : public Component {
public:
    PhaseVoltageSource(int x, int y) : Component("phase_vsource", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/phase_vsource.png") {
        setDefaultValue();
    }

    void setDefaultValue()  {
        value = "1V 100Hz 0°"; // دامنه، فرکانس پایه، فاز
        valueLabel->setPlainText(value);
    }
};
class Diode : public Component {
public:
    Diode(int x, int y) : Component("diode", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/diode.png") {
        setDefaultValue();
    }
};


class Wire : public Component {
public:
    Wire(int x, int y) : Component("wire", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/wire.png") {}
};

class Ground : public Component {
public:
    Ground(int x, int y) : Component("ground", x, y, "C:/Users/ASUS/CLionProjects/untitled42/resources/ground.png") {}
};
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


protected:
    bool eventFilter(QObject *obj, QEvent *event) override;  // برای گرفتن کلیک/دابل‌کلیک صحنه

private:
    QGraphicsView *view;
    QList<Component*> components;
    MyScene *scene = nullptr;
    ProbeType m_placementMode = ProbeType::Voltage;




    QMainWindow*              plotWindow = nullptr;
    QChart*         chart = nullptr;
    QChartView*     chartView = nullptr;
    QValueAxis* axisX     = nullptr;
    QValueAxis* axisY     = nullptr;
    // نگه‌داری سری‌ها با نام (برای تغییر رنگ/پاک‌کردن و ...)
    QMap<QString, QLineSeries*> seriesByName;


    // وضعیت Double Cursor
    bool firstCursorSelected = false;
    QPointF firstCursorPoint;


    // لیست سری‌ها برای auto-zoom و cursor
    QList<QLineSeries*> seriesList;

    // پالت رنگ و ایندکس رنگ بعدی
    QVector<QColor> colorPalette;
    int nextColorIndex = 0;

    // کمکی‌ها
    void ensurePlotWindow();
    QColor nextSeriesColor() const;
    void addSeries(const QString& name, const QVector<QPointF>& points);
    void changeSeriesColor(const QString& name, const QColor& color);
    void updateLegendMarkerStyle(QLineSeries* s);



    // کمک‌تابع‌ها (فقط declaration)
    void attachSeries(QLineSeries* s);
    void autoZoom();
    void scaleAxes(double sx, double sy);



    bool isDrawingWire = false;
    QPointF wireStartPoint;
    QGraphicsLineItem *tempWire = nullptr;
    // برای سیم‌کشی
    bool wireModeActive = false;
    QGraphicsLineItem* currentWire = nullptr;

    // برای گرید
    GridItem* grid = nullptr;

    // برای انتخاب المان‌ها
    QList<Component*> selectedComponents;

    void startDrawingWire(const QPointF &point);
    void continueDrawingWire(const QPointF &point);
    void finishDrawingWire(const QPointF &point);



    double simulation_t0 = 0.0;
    double simulation_stopTime = 1.0;
    double simulation_maxTimestep = 0.01;

    void openSimulationDialog();
    void setupMenus();
    void setupCanvas();
    void addComponent(const QString &type);
    void loadProjectFromFile(const QString &fileName);
    void loadSubcircuitFromFile(const QString& fileName);
    void addProbe(ProbeType type, int x, int y);
    void addProbe(ProbeType type, const QPointF &pos);
    void addNode(int nodeId, const QPointF &position); // ساخت نود
    QVector<QPointF> loadSimulationData(const QString &filePath);
    void plotSignal(const QVector<QPointF> &points);
    void addComponentLabel(Component* comp);
    void editComponentValue(Component* comp);

    QList<NetLabel*> netLabels;
    bool netLabelMode = false;

    void addNetLabel(const QPointF& position);
    void connectNetLabels();


    void saveProjectToFile(const QString &fileName);
    //void loadProjectFromFile(const QString &fileName);



    // متغیرهای جدید برای تحلیل مدار
    bool isAnalyzingCircuit = false;
    QList<Component*> circuitForAnalysis;




    bool isSelectingSubcircuit = false;
    bool isSelectingTerminals = false;
    QList<Component*> selectedForSubcircuit;
    QVector<QPointF> selectedTerminals;
    SubCircuit* currentSubcircuit = nullptr;

    void runACSimulation(double startFreq, double stopFreq, int steps);
    void runPhaseSimulation(double startPhase, double stopPhase, double baseFreq, int steps);
    void runTransientSimulation();

    QList<QGraphicsLineItem*> netConnections; // برای ذخیره خطوط اتصال net labels
    bool pendingPlaceNode = false; // وقتی true شد، کلیک بعدی نود می‌سازه
    int nextNodeId = 1;            // شمارنده نودها
private slots:
    void saveSubcircuit();
    void loadSubcircuit();
    void rotateSelectedItem();
    void deleteSelectedItems();
    void onSceneDoubleClicked(const QPointF &pos);

    void analyzeCircuitForSubcircuit();
    void calculateEquivalentCircuit();
    void showEquivalentCircuitDialog();

    void onTransientSimulationTriggered();
    void onACSimulationTriggered();
    void onPhaseSimulationTriggered();


    void createSubcircuit();
    //void manageSubcircuits();
    void onTerminalSelected(const QPointF &point);
    void finishSubcircuitCreation();
    void cancelSubcircuitCreation();
};

#endif // MAINWINDOW_H
