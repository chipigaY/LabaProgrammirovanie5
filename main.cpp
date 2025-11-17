#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

using namespace std;

class Vehicle {
protected:
    string brand;
    string model;
    int year;
    double price;
    double maxSpeed;

public:
    Vehicle(string b, string m, int y, double p, double ms)
        : brand(b), model(m), year(y), price(p), maxSpeed(ms) {
    }

    virtual ~Vehicle() = default;

    virtual void startEngine() = 0;
    virtual void stopEngine() = 0;
    virtual string getVehicleType() const = 0;
    virtual void displayInfo() const {
        cout << "Тип: " << getVehicleType() << endl;
        cout << "Марка: " << brand << endl;
        cout << "Модель: " << model << endl;
        cout << "Год выпуска: " << year << endl;
        cout << "Цена: $" << price << endl;
        cout << "Макс. скорость: " << maxSpeed << " км/ч" << endl;
    }

    double calculateDepreciation(int currentYear) const {
        int age = currentYear - year;
        return price * (1 - age * 0.1);
    }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    double getMaxSpeed() const { return maxSpeed; }
    void setBrand(const string& b) { brand = b; }
    void setModel(const string& m) { model = m; }
    void setYear(int y) { year = y; }
    void setPrice(double p) { price = p; }
    void setMaxSpeed(double ms) { maxSpeed = ms; }
};

class Car : public Vehicle {
private:
    int numberOfDoors;
    string fuelType;
    double engineCapacity;
    bool hasAirConditioning;

public:
    Car(string b, string m, int y, double p, double ms,
        int doors, string fuel, double engineCap, bool ac)
        : Vehicle(b, m, y, p, ms), numberOfDoors(doors),
        fuelType(fuel), engineCapacity(engineCap), hasAirConditioning(ac) {
    }

    void startEngine() override {
        cout << "Запуск двигателя автомобиля " << brand << " " << model << endl;
        cout << "Двигатель работает плавно" << endl;
    }

    void stopEngine() override {
        cout << "Остановка двигателя автомобиля " << brand << " " << model << endl;
    }

    string getVehicleType() const override {
        return "Автомобиль";
    }
    void honk() const {
        cout << "Автомобиль " << brand << " " << model << " сигналит" << endl;
    }

    void activateAirConditioning() const {
        if (hasAirConditioning) {
            cout << "Кондиционер включен" << endl;
        }
        else {
            cout << "Кондиционер не доступен в этой модели" << endl;
        }
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Количество дверей: " << numberOfDoors << endl;
        cout << "Тип топлива: " << fuelType << endl;
        cout << "Объем двигателя: " << engineCapacity << " л" << endl;
        cout << "Кондиционер: " << (hasAirConditioning ? "есть" : "нет") << endl;
        cout << "------------------------" << endl;
    }
    int getNumberOfDoors() const { return numberOfDoors; }
    string getFuelType() const { return fuelType; }
    double getEngineCapacity() const { return engineCapacity; }
    bool getHasAirConditioning() const { return hasAirConditioning; }
};

class Bicycle : public Vehicle {
private:
    int numberOfGears;
    bool hasElectricMotor;
    string frameMaterial;
    double wheelDiameter;

public:
    Bicycle(string b, string m, int y, double p, double ms,
        int gears, bool electric, string frame, double wheel)
        : Vehicle(b, m, y, p, ms), numberOfGears(gears),
        hasElectricMotor(electric), frameMaterial(frame), wheelDiameter(wheel) {
    }

    void startEngine() override {
        if (hasElectricMotor) {
            cout << "Включение электромотора велосипеда " << brand << " " << model << endl;
        }
        else {
            cout << "Велосипед " << brand << " " << model << " готов к поездке (двигатель не требуется)" << endl;
        }
    }

    void stopEngine() override {
        if (hasElectricMotor) {
            cout << "Выключение электромотора велосипеда " << brand << " " << model << endl;
        }
        else {
            cout << "Велосипед " << brand << " " << model << " остановлен" << endl;
        }
    }

    string getVehicleType() const override {
        return hasElectricMotor ? "Электровелосипед" : "Велосипед";
    }
    void ringBell() const {
        cout << "Дзинь-дзинь! Велосипед " << brand << " " << model << " звонит в звонок" << endl;
    }

    void changeGear(int gear) const {
        if (gear >= 1 && gear <= numberOfGears) {
            cout << "Переключение на передачу " << gear << endl;
        }
        else {
            cout << "Недопустимая передача. Доступно передач: " << numberOfGears << endl;
        }
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Количество передач: " << numberOfGears << endl;
        cout << "Электромотор: " << (hasElectricMotor ? "есть" : "нет") << endl;
        cout << "Материал рамы: " << frameMaterial << endl;
        cout << "Диаметр колес: " << wheelDiameter << " дюймов" << endl;
        cout << "------------------------" << endl;
    }
    int getNumberOfGears() const { return numberOfGears; }
    bool getHasElectricMotor() const { return hasElectricMotor; }
    string getFrameMaterial() const { return frameMaterial; }
    double getWheelDiameter() const { return wheelDiameter; }
};

class Lorry : public Vehicle {
private:
    double cargoCapacity;
    int numberOfAxles;
    bool hasTrailer;
    string cargoType;

public:
    Lorry(string b, string m, int y, double p, double ms,
        double capacity, int axles, bool trailer, string cargo)
        : Vehicle(b, m, y, p, ms), cargoCapacity(capacity),
        numberOfAxles(axles), hasTrailer(trailer), cargoType(cargo) {
    }

    void startEngine() override {
        cout << "Запуск дизельного двигателя грузовика " << brand << " " << model << endl;
        cout << "Двигатель работает мощно и громко" << endl;
    }

    void stopEngine() override {
        cout << "Остановка двигателя грузовика " << brand << " " << model << endl;
    }

    string getVehicleType() const override {
        return "Грузовик";
    }
    void loadCargo(double weight, const string& cargo) {
        if (weight <= cargoCapacity) {
            cout << "Загружено " << weight << " тонн " << cargo << endl;
            cargoType = cargo;
        }
        else {
            cout << "Перегруз! Максимальная грузоподъемность: " << cargoCapacity << " тонн" << endl;
        }
    }

    void unloadCargo() {
        cout << "Разгрузка " << cargoType << " завершена" << endl;
        cargoType = "пустой";
    }

    void attachTrailer() {
        if (!hasTrailer) {
            hasTrailer = true;
            cout << "Прицеп присоединен" << endl;
        }
        else {
            cout << "Прицеп уже присоединен" << endl;
        }
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Грузоподъемность: " << cargoCapacity << " тонн" << endl;
        cout << "Количество осей: " << numberOfAxles << endl;
        cout << "Прицеп: " << (hasTrailer ? "есть" : "нет") << endl;
        cout << "Тип груза: " << cargoType << endl;
        cout << "------------------------" << endl;
    }
    double getCargoCapacity() const { return cargoCapacity; }
    int getNumberOfAxles() const { return numberOfAxles; }
    bool getHasTrailer() const { return hasTrailer; }
    string getCargoType() const { return cargoType; }
};

class Airplane : public Vehicle {
private:
    double maxAltitude;
    int passengerCapacity;
    string aircraftType;
    bool isFlying;
    bool engineRunning;

public:
    Airplane(string b, string m, int y, double p, double ms,
        double altitude, int passengers, string type)
        : Vehicle(b, m, y, p, ms), maxAltitude(altitude),
        passengerCapacity(passengers), aircraftType(type),
        isFlying(false), engineRunning(false) {
    }

    void startEngine() override {
        if (!engineRunning) {
            cout << "Запуск реактивных двигателей самолета " << brand << " " << model << endl;
            cout << "Двигатели набирают обороты с характерным гулом" << endl;
            engineRunning = true;
        }
        else {
            cout << "Двигатели самолета " << brand << " " << model << " уже работают" << endl;
        }
    }

    void stopEngine() override {
        if (engineRunning) {
            cout << "Остановка двигателей самолета " << brand << " " << model << endl;
            cout << "Двигатели постепенно затихают" << endl;
            engineRunning = false;

            if (isFlying) {
                cout << "ВНИМАНИЕ! Двигатель остановлен во время полета!" << endl;
                emergencyLanding();
            }
        }
        else {
            cout << "Двигатели самолета " << brand << " " << model << " уже остановлены" << endl;
        }
    }

    void takeOff() {
        if (!engineRunning) {
            cout << "Невозможно взлететь! Двигатели не запущены" << endl;
            return;
        }

        if (!isFlying) {
            cout << "Самолет " << brand << " " << model << " взлетает" << endl;
            isFlying = true;
        }
        else {
            cout << "Самолет уже в полете!" << endl;
        }
    }

    void land() {
        if (isFlying) {
            cout << "Самолет " << brand << " " << model << " совершает посадку" << endl;
            cout << "Выпускает шасси, снижает скорость..." << endl;
            isFlying = false;
        }
        else {
            cout << "Самолет уже на земле!" << endl;
        }
    }

    void emergencyLanding() {
        cout << "АВАРИЙНАЯ ПОСАДКА! Самолет " << brand << " " << model << endl;
        cout << "Поиск подходящей площадки для посадки..." << endl;
        isFlying = false;
        cout << "Аварийная посадка завершена" << endl;
    }

    void setAltitude(double altitude) {
        if (!isFlying) {
            cout << "Невозможно изменить высоту! Самолет на земле" << endl;
            return;
        }

        if (!engineRunning) {
            cout << "ВНИМАНИЕ! Двигатели не работают, самолет теряет высоту!" << endl;
            return;
        }

        if (altitude <= maxAltitude) {
            cout << "Самолет набирает высоту " << altitude << " метров" << endl;
        }
    }

    void checkFlightReadiness() const {
        cout << "=== ПРОВЕРКА ГОТОВНОСТИ К ПОЛЕТУ ===" << endl;
        cout << "Двигатели: " << (engineRunning ? "работают" : "не работают") << endl;
        cout << "Состояние: " << (isFlying ? "в полете" : "на земле") << endl;

        if (engineRunning && !isFlying) {
            cout << "Готов к взлету!" << endl;
        }
        else if (!engineRunning && isFlying) {
            cout << "Мы все умрем" << endl;
        }
    }

    string getVehicleType() const override {
        return "Самолет";
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Максимальная высота: " << maxAltitude << " метров" << endl;
        cout << "Вместимость пассажиров: " << passengerCapacity << " человек" << endl;
        cout << "Тип самолета: " << aircraftType << endl;
        cout << "Двигатель: " << (engineRunning ? "работает" : "остановлен") << endl;
        cout << "Состояние: " << (isFlying ? "в полете" : "на земле") << endl;
        cout << "------------------------" << endl;
    }

    double getMaxAltitude() const { return maxAltitude; }
    int getPassengerCapacity() const { return passengerCapacity; }
    string getAircraftType() const { return aircraftType; }
    bool getIsFlying() const { return isFlying; }
    bool isEngineRunning() const { return engineRunning; }
};

class Garage {
private:
    vector<unique_ptr<Vehicle>> vehicles;

public:
    void addVehicle(unique_ptr<Vehicle> vehicle) {
        cout << "Добавлено: " << vehicle->getVehicleType() << " "
            << vehicle->getBrand() << " " << vehicle->getModel() << endl;
        vehicles.push_back(move(vehicle));
    }
    void removeVehicle(int index) {
        if (index >= 0 && index < vehicles.size()) {
            auto& removed = vehicles[index];
            cout << "Удалено: " << removed->getVehicleType() << " "
                << removed->getBrand() << " " << removed->getModel() << endl;
            vehicles.erase(vehicles.begin() + index);
        }
        else {
            cout << "Неверный индекс" << endl;
        }
    }
    void displayAllVehicles() const {
        cout << "=== ВСЕ ТРАНСПОРТНЫЕ СРЕДСТВА В ГАРАЖЕ ===" << endl;
        if (vehicles.empty()) {
            cout << "Гараж пуст" << endl;
        }
        else {
            for (size_t i = 0; i < vehicles.size(); i++) {
                cout << "[" << i << "] ";
                vehicles[i]->displayInfo();
            }
        }
    }
    vector<Vehicle*> findVehiclesByBrand(const string& brand) const {
        vector<Vehicle*> result;
        for (const auto& vehicle : vehicles) {
            if (vehicle->getBrand() == brand) {
                result.push_back(vehicle.get());
            }
        }
        return result;
    }
    void startAllEngines() const {
        cout << "=== ЗАПУСК ВСЕХ ДВИГАТЕЛЕЙ ===" << endl;
        for (const auto& vehicle : vehicles) {
            vehicle->startEngine();
        }
        cout << endl;
    }
    void stopAllEngines() const {
        cout << "=== ОСТАНОВКА ВСЕХ ДВИГАТЕЛЕЙ ===" << endl;
        for (const auto& vehicle : vehicles) {
            vehicle->stopEngine();
        }
        cout << endl;
    }
    double calculateTotalValue() const {
        double total = 0;
        for (const auto& vehicle : vehicles) {
            total += vehicle->getPrice();
        }
        return total;
    }
    size_t getVehicleCount() const {
        return vehicles.size();
    }
    void demonstrateSpecificMethods() const {
        cout << "=== ДЕМОНСТРАЦИЯ СПЕЦИФИЧНЫХ МЕТОДОВ ===" << endl;
        for (const auto& vehicle : vehicles) {
            if (auto car = dynamic_cast<Car*>(vehicle.get())) {
                cout << "Автомобиль " << car->getBrand() << ":" << endl;
                car->honk();
                car->activateAirConditioning();
            }
            else if (auto bicycle = dynamic_cast<Bicycle*>(vehicle.get())) {
                cout << "Велосипед " << bicycle->getBrand() << ":" << endl;
                bicycle->ringBell();
                bicycle->changeGear(3);
            }
            else if (auto lorry = dynamic_cast<Lorry*>(vehicle.get())) {
                cout << "Грузовик " << lorry->getBrand() << ":" << endl;
                lorry->loadCargo(5, "песок");
            }
            else if (auto airplane = dynamic_cast<Airplane*>(vehicle.get())) {
                cout << "Самолет " << airplane->getBrand() << ":" << endl;

                cout << "1. Проверка готовности:" << endl;
                airplane->checkFlightReadiness();

                cout << "2. Попытка взлететь без запуска двигателя:" << endl;
                airplane->takeOff();

                cout << "3. Запуск двигателя:" << endl;
                airplane->startEngine();

                cout << "4. Взлет:" << endl;
                airplane->takeOff();

                cout << "5. Набор высоты:" << endl;
                airplane->setAltitude(10000);

                cout << "6. Остановка двигателя в полете:" << endl;
                airplane->stopEngine();

                cout << "7. Проверка состояния после аварийной посадки:" << endl;
                airplane->checkFlightReadiness();
            }
            cout << endl;
        }
    }

    void demonstrateDepreciation() const {
        cout << "=== РАСЧЕТ АМОРТИЗАЦИИ ===" << endl;
        for (size_t i = 0; i < vehicles.size(); i++) {
            double depreciation = vehicles[i]->calculateDepreciation(2024);
            cout << vehicles[i]->getBrand() << " " << vehicles[i]->getModel()
                << ": остаточная стоимость $" << depreciation << endl;
        }
        cout << endl;
    }
};

int main() {
    Garage garage;

    garage.addVehicle(make_unique<Car>("Toyota", "Camry", 2022, 25000, 220,
        4, "Бензин", 2.5, true));

    garage.addVehicle(make_unique<Car>("Tesla", "Model 3", 2023, 45000, 250,
        4, "Электричество", 0, true));

    garage.addVehicle(make_unique<Bicycle>("Trek", "FX 2", 2023, 800, 45,
        21, false, "Алюминий", 28));

    garage.addVehicle(make_unique<Bicycle>("Giant", "Explore E+", 2023, 2500, 60,
        9, true, "Карбон", 27.5));

    garage.addVehicle(make_unique<Lorry>("Volvo", "FH16", 2021, 120000, 140,
        20.0, 3, true, "Мебель"));

    garage.addVehicle(make_unique<Lorry>("MAN", "TGX", 2020, 95000, 130,
        15.0, 2, false, "Строительные материалы"));

    garage.addVehicle(make_unique<Airplane>("Boeing", "737", 2019, 85000000, 946,
        12500, 215, "Пассажирский"));

    garage.addVehicle(make_unique<Airplane>("Airbus", "A320", 2020, 92000000, 903,
        11800, 180, "Пассажирский"));

    cout << "\n";

    garage.displayAllVehicles();
    garage.startAllEngines();
    garage.stopAllEngines();
    garage.demonstrateSpecificMethods();
    garage.demonstrateDepreciation();

    cout << "Общая стоимость всех транспортных средств: $"
        << garage.calculateTotalValue() << endl;

    cout << "\n=== ПОИСК ТРАНСПОРТНЫХ СРЕДСТВ BOEING ===" << endl;
    auto boeingVehicles = garage.findVehiclesByBrand("Boeing");
    for (auto vehicle : boeingVehicles) {
        vehicle->displayInfo();
    }

    cout << "\n=== УДАЛЕНИЕ ТРАНСПОРТНОГО СРЕДСТВА ===" << endl;
    garage.removeVehicle(0);

    cout << "\n=== ОБНОВЛЕННЫЙ СПИСОК ТРАНСПОРТНЫХ СРЕДСТВ ===" << endl;
    garage.displayAllVehicles();

    return 0;
}
