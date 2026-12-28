qt_add_executable(${APP_NAME}
    main.cpp
)

set(QML_FILES
    qml/Main.qml
    qml/MFonts.qml
    qml/MColors.qml
)

set_source_files_properties(qml/MColors.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

set_source_files_properties(qml/MFonts.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(${APP_NAME}
    URI ${APP_PACKAGE_NAME}
    VERSION 1.0
    QML_FILES ${QML_FILES}
    DEPENDENCIES
    QtQml
    QtQuick
    QtQuick.Controls
)

qt_add_translations(${APP_NAME}
    RESOURCE_PREFIX "/i18n"  # Важно: это создаст виртуальный путь ":/i18n/"
    TS_FILES
    i18n/${APP_NAME}_ru_RU.ts
    i18n/${APP_NAME}_en.ts
)

# Регистрируем ассеты с удобным префиксом
qt_add_resources(${APP_NAME} "app_assets"
    PREFIX "/assets"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/../assets"
    FILES
    "../assets/fonts/Buira/Buira.otf"
    "../assets/fonts/681-font.otf"
    "../assets/fonts/droidsansmono.ttf"
    "../assets/fonts/nasalization-rg.otf"
)
message(STATUS "QT_I18N_SOURCE_LANGUAGE: ${QT_I18N_SOURCE_LANGUAGE}")
message(STATUS "QT_I18N_TRANSLATED_LANGUAGES: ${QT_I18N_TRANSLATED_LANGUAGES}")

target_compile_definitions(${APP_NAME} PRIVATE
    $<$<CONFIG:Debug>:
    QML_DEV_IMPORT_PATH="${QT_QML_OUTPUT_DIRECTORY}"
    >
)

target_link_libraries(${APP_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Qml            # Базовый QML движок
    Qt6::Quick          # Необходим для визуального UI <-- обязательно, если есть #include <QQuickWindow>
    Qt6::QuickControls2 # Необходим для работы Popup и Button
    # Подключаем ваши внутренние модули, чтобы IDE видела весь проект в едином контексте:
    CoreModule
    AndroidUtilsModule
)

if(ANDROID)
    set_target_properties(${APP_NAME} PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android/"
        QT_ANDROID_PACKAGE_NAME ${APP_PACKAGE_NAME}
        QT_ANDROID_APP_ICON "@mipmap/ic_launcher"
        QT_ANDROID_TARGET_SDK_VERSION 35
        QT_ANDROID_MIN_SDK_VERSION 26
        QT_ANDROID_VERSION_NAME ${APP_VERSION}
        QT_ANDROID_VERSION_CODE ${APP_VERSION_CODE}
    )

# --- Android 13+ ---------------------------
qt_add_android_permission(${APP_NAME}
    NAME android.permission.POST_NOTIFICATIONS
    ATTRIBUTES minSdkVersion 33
)

# --- Vibrate --------------
qt_add_android_permission(${APP_NAME}
    NAME android.permission.VIBRATE
)

# --- Хранилище ---
qt_add_android_permission(${APP_NAME}
    NAME android.permission.READ_EXTERNAL_STORAGE
)

endif()

install(TARGETS ${APP_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# === DEPLOYMENT CONFIG ===
#include(GNUInstallDirs)

# === MODERN DEPLOYMENT (Qt 6.5+) ===
qt_generate_deploy_qml_app_script(
    TARGET ${APP_NAME}
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
    # Qt автоматически просканирует QML-импорты, скопирует либы, плагины и создаст qt.conf
)
install(SCRIPT ${deploy_script})
