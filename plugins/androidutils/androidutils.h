#pragma once
#include <QObject>
#include <QString>
#include <QtQml>
#include <QPermission>

#ifdef Q_OS_ANDROID
#  include <QJniObject>
#  include <QCoreApplication>
#endif

class AndroidUtils : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
public:

    /**
     * @brief create
     * @param qmlEngine not used
     * @param jsEngine not used
     * @return static ImageDataManager*
     * @note Вызывается движком @sa qmlEngine для "ленивого" динамического создания Singleton экземпляра класса
     */
    static AndroidUtils* create(QQmlEngine* qmlEngine, QJSEngine* jsEngine);

    // Метод, который мы будем вызывать из QML
    Q_INVOKABLE void showToast(const QString &message, bool isLong = false);
    Q_INVOKABLE void hideSplashScreen();
signals:

private:
    /**
     * @brief AndroidUtils
     * @param parent
     * @note Приватный конструктор
     *              Особенности
     * Объекты такого класса могут создаваться только внутри его методов
     * (например, статических).
     * Попытка создать объект извне вызовет ошибку компиляции.
     * Приватный конструктор часто используется вместе с паттернами проектирования
     * и для повышения безопасности кода.
     *              Когда использовать
     * Если нужно ограничить создание объектов класса.
     * Для реализации Singleton.
     * Для классов-утилит, не требующих состояния.
     */

    explicit AndroidUtils(QObject *parent = nullptr) ;
    // ✅ Атомарный указатель: безопасно читать из любого потока
    inline static QAtomicPointer<AndroidUtils> s_instance{nullptr};

#ifdef Q_OS_ANDROID
    // Inline-функция для централизованного получения и валидации контекста
    inline QJniObject getAndroidContext() const
    {
        QJniObject ctx = QNativeInterface::QAndroidApplication::context();
        if (!ctx.isValid()) {
#ifdef QT_DEBUG
            qWarning() << "[AndroidUtils] Критическая ошибка: не удалось получить Android Context";
#endif
            return QJniObject();
        }
        return ctx;
    }

    // Добавляем централизованный метод получения packageName
    inline QString getAndroidPackageName() const
    {
        QJniObject activity = getAndroidContext();
        if (!activity.isValid()) return QString();

        QJniObject packageName = activity.callObjectMethod("getPackageName", "()Ljava/lang/String;");
        if (!packageName.isValid()) {
#ifdef QT_DEBUG
            qWarning() << "[AndroidUtils] Критическая ошибка: не удалось получить Android getPackageName";
#endif
            return QString();
        }
        return packageName.toString();
    }
#endif
};
