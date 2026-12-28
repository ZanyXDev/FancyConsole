#include "androidutils.h"

#ifdef Q_OS_ANDROID
#include <QJniObject>
#include <QCoreApplication>
#include <QJniEnvironment>
#endif

// Используем std::atomic для потокобезопасного флага
AndroidUtils *AndroidUtils::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)

    if (s_instance.loadAcquire() == nullptr) {
        auto* instance = new AndroidUtils();
        s_instance.storeRelease(instance);
        return instance;
    }

    return s_instance.loadAcquire();
}

/**
 * @brief AndroidUtils::showToast
 * @param message
 * @param isLong
 * @note Класс AndroidUtils реализован как синглтон (QML_SINGLETON), который создается при старте приложения
 * и живет до его завершения (aboutToQuit). Риск того, что объект будет уничтожен во время выполнения
 * асинхронной лямбды в главном потоке, отсутствует. Захват this здесь полностью корректен.
 */
void AndroidUtils::showToast(const QString &message, bool isLong)
{
#ifdef Q_OS_ANDROID
    // 1. Добавлен 'this' в захват
    // 2. Явно указан возвращаемый тип -> QVariant для соответствия сигнатуре Qt 6
    QNativeInterface::QAndroidApplication::runOnAndroidMainThread([this, message, isLong]() -> QVariant {
        QJniObject activity = getAndroidContext();
        if (!activity.isValid()) return {};

        QJniObject javaMessage = QJniObject::fromString(message);
        jint duration = isLong ? 1 : 0; // 1 = Toast.LENGTH_LONG, 0 = Toast.LENGTH_SHORT

        QJniObject toast = QJniObject::callStaticObjectMethod(
            "android/widget/Toast",
            "makeText",
            "(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;",
            activity.object<jobject>(),
            javaMessage.object<jstring>(),
            duration
            );

        if (toast.isValid()) {
            toast.callMethod<void>("show");
        }

        return {}; // Возвращаем пустой QVariant, как того требует сигнатура
    });
#else
    qDebug() << "Toast (Desktop emulation):" << message;
#endif
}

void AndroidUtils::hideSplashScreen()
{
#if defined(Q_OS_ANDROID)
    QString pkgName = getAndroidPackageName();
    if (pkgName.isEmpty()) return;

    QString javaPath = pkgName;
    javaPath.replace('.', '/');
    QString className = javaPath + "/MainActivity";

    // Вызываем статический метод
    QJniObject::callStaticMethod<void>(
        className.toUtf8().constData(),
        "setQtRendered"
        );
#else
    qDebug() << Q_FUNC_INFO << "hideSplashScreen (Desktop emulation)";
#endif
}

AndroidUtils::AndroidUtils(QObject *parent)
    : QObject(parent)
{
    qDebug() << Q_FUNC_INFO << "[INIT_ORDER] >>> AndroidUtils created";
//    connect(qApp, &QCoreApplication::aboutToQuit, this, &AndroidUtils::stopService, Qt::UniqueConnection);
}
