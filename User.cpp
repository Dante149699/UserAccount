#include <cctype>   // для функции tolower (приведение символа к нижнему регистру)
#include <string>   // для работы со строками std::string
#include <iostream> // для ввода/вывода (cin, cout)
using namespace std;


// Название приложения — глобальная константа
string const nameApp = "CheremshaFit";


// Класс, описывающий учётную запись пользователя.
// Инкапсулирует данные (email, пароль, счётчик неудач, флаг блокировки)
// и предоставляет публичные методы для работы с ними.
class UserAccount {

private:
    // Приватные поля — доступны только изнутри класса
    string email;              // логин (email) пользователя
    string password;           // пароль
    int failedAttempts = 0;    // количество неудачных попыток входа/смены пароля
    bool isBlocked = false;    // флаг блокировки аккаунта

public:
    // Регистрация новой учётной записи (проверка email и длины пароля)
    bool registerAccount(string email, string password);

    // Вход в аккаунт; при 3-х неудачах аккаунт блокируется
    bool login(string attemptEmail, string attemptPassword);

    // Смена пароля с проверкой старого пароля и длины нового
    bool changePassword(string oldPassword, string newPassword);

    // Геттеры для доступа к приватным полям (сами поля остаются закрытыми)
    string getEmail();
    int getFailedAttempts();
    bool getBlocked();

};


// ---- Реализация геттеров ----

string UserAccount::getEmail() {
    return email;
}


int UserAccount::getFailedAttempts() {
    return failedAttempts;
}


bool UserAccount::getBlocked() {
    return isBlocked;
}


// Вспомогательная функция: спрашивает у пользователя "да/нет" и обрабатывает ответ.
// Возвращает true для "yes" и false для "no". Если ответ не распознан —
// запрашивает заново, пока не получит корректный ответ.
bool answerFunction(string answer) {
    while (true) {
        // Приводим ответ к нижнему регистру, чтобы "Yes", "YES", "yEs" считались одинаковыми
        for (int i = 0; i < answer.size(); ++i) {
            answer[i] = tolower(answer[i]);
        }

        if (answer == "yes") {
            cout << "Glad to hear that! :) " << endl;
            cout << endl;
            return true;
        }
        else if (answer == "no") {
            cout << "It s a pity, that we have to say goodbye :(" << endl;
            return false;
        }
        else {
            // Не распознали — просим ввести снова (и цикл повторится)
            cout << "I dont understand answer. Please enter yes or no: " << endl;
            cin >> answer;
        }
    }
}


// Похожая функция, но с другими сообщениями — используется для вопроса
// "Вы уже зарегистрированы?" и предложения зарегистрироваться.
bool answerFunction2(string answer) {
    while (true) {
        for (int i = 0; i < answer.size(); ++i) {
            answer[i] = tolower(answer[i]);
        }

        if (answer == "yes") {
            cout << "That s awesome! :) " << endl;
            cout << endl;
            return true;
        }
        else if (answer == "no") {
            cout << "That s a pity :(. In that case, would you like to register? (yes/no)" << endl;
            cout << endl;
            return false;
        }
        else {
            cout << "I dont understand answer. Please enter yes or no: " << endl;
            cin >> answer;
        }
    }
}


// Запрашивает у пользователя логин/пароль и пытается зарегистрировать аккаунт.
// Возвращает true, если регистрация успешна, иначе false (тогда main повторит попытку).
bool printRegister(UserAccount& user) {
    string login;
    string password;

    cout << "Enter a username (Example: name123@gmail.com): " << endl;
    cin >> login;

    cout << "Enter a password (The password must contain at least 8 characters): " << endl;
    cin >> password;

    if (user.registerAccount(login, password)) {
        cout << "Account created" << endl;
        return true;
    }
    else {
        cout << "Invalid email or password" << endl;
        return false;
    }
}


// Реализация регистрации: email должен содержать '@', пароль — не короче 8 символов
bool UserAccount::registerAccount(string newEmail, string newPassword) {
    if (newEmail.find('@') != string::npos && newPassword.size() >= 8) {
        email = newEmail;
        password = newPassword;
        return true;
    }
    else
        return false;
}


// Реализация входа в аккаунт
bool UserAccount::login(string attemptEmail, string attemptPassword) {

    if (attemptEmail == email && attemptPassword == password) {
        // Успешный вход — сбрасываем счётчик неудач
        cout << "Login succesful" << endl;
        failedAttempts = 0;
        return true;
    }
    else {
        // Неудачная попытка — увеличиваем счётчик
        failedAttempts++;

        if (failedAttempts <= 2) {
            // Пока попыток меньше 3 — просто сообщаем об ошибке
            cout << "Invalid email or password" << endl;
            cout << endl;
        }
        else {
            // На третьей неудаче — блокируем аккаунт
            cout << "Account blocked due to too many failed attempts!" << endl;
            isBlocked = true;
        }

        return false;
    }
}


// Реализация смены пароля
bool UserAccount::changePassword(string oldPassword, string newPassword) {

    if (oldPassword != password) {
        // Старый пароль введён неверно — увеличиваем счётчик неудач
        failedAttempts++;

        if (failedAttempts <= 2) {
            cout << "Try again, your old password is not correctly" << endl;
            cout << endl;
        }
        else {
            cout << "Account blocked due to too many failed attempts!" << endl;
            isBlocked = true;
        }

        return false;
    }
    else if (newPassword.size() < 8) {
        // Новый пароль слишком короткий — отказ (без блокировки)
        cout << "New password is too short" << endl;
        return false;
    }
    else {
        // Всё корректно — меняем пароль и сбрасываем счётчик
        password = newPassword;
        failedAttempts = 0;

        cout << "Password changed successfully" << endl;
        return true;
    }
}


int main() {
    // Переменные для ввода пользователя
    string password;
    string newPassword;
    string login;
    string answer;

    // Создаём объект учётной записи (пока пустой, не зарегистрированный)
    UserAccount user;

    cout << "Hi! Welcome to our app: " << nameApp << endl;
    cout << endl;

    // ---- Шаг 1: предложение создать аккаунт ----
    cout << "Would you like to create an account in our app? (yes/no)" << endl;
    cin >> answer;
    cout << endl;

    if (answerFunction(answer)) {
        // Повторяем запрос регистрации, пока пользователь не введёт корректные данные
        while (printRegister(user) != true);
    }
    else {
        return 0; // отказался — выходим
    }

    cout << "Great! You now have access to a wide range of features in our app" << endl;
    cout << endl;

    // ---- Шаг 2: имитация повторного открытия приложения ----
    // (после "долгого времени" пользователь снова заходит в приложение)

    cout << "You are already registered in our app (yes/no)" << endl;
    cin >> answer;
    cout << endl;

    if (answerFunction2(answer)) {
        // Пользователь утверждает, что уже зарегистрирован — пытаемся войти.
        // Цикл работает, пока не будет 3 неудачных попытки (после чего аккаунт блокируется).
        while (user.getFailedAttempts() < 3) {
            cout << "Enter a username (Example: name123@gmail.com): " << endl;
            cin >> login;

            cout << "Enter a password (The password must contain at least 8 characters): " << endl;
            cin >> password;

            if (user.login(login, password))
                break; // успешный вход — выходим из цикла
        }
    }
    else {
        // Если пользователь ответил "no", программа предлагает зарегистрироваться.
        // ВНИМАНИЕ: здесь есть логическая шероховатость — answerFunction2 уже
        // показала сообщение "would you like to register?", но ввод ответа
        // на этот вопрос происходит уже в main через дополнительный cin >> answer.
        cin >> answer;

        if (answerFunction(answer))
            while (printRegister(user) != true);
        else
            return 0;
    }

    cout << endl;

    // ---- Шаг 3: предложение сменить пароль ----
    cout << "Do you want to change your password? (yes/no) " << endl;
    cin >> answer;

    if (answerFunction(answer)) {
        // Пока не будет 3 неудачных попыток — пытаемся сменить пароль
        while (user.getFailedAttempts() < 3) {
            cout << "Enter your current password: " << endl;
            cin >> password;
            cout << endl;

            cout << "Enter a new password (The password must contain at least 8 characters): " << endl;
            cin >> newPassword;

            if (user.changePassword(password, newPassword))
                break; // успешная смена — выходим
        }

        // Если аккаунт был заблокирован в процессе — сообщаем об этом
        if (user.getBlocked() == true) {
            cout << "Cannot change password account is blocked" << endl;
        }
    }
    else
        return 0;

    cout << endl;
}
