option(WILDPALMS_PLUCKER_PLUGIN_V2
    "Build the new IBackendPlugin-based Plucker plugin" ON)

if (WILDPALMS_PLUCKER_PLUGIN_V2)
    kcoreaddons_add_plugin(wildpalms_plucker_v2
        SOURCES
            pluckerbackendplugin.cpp        pluckerbackendplugin.h
            pluckerblobbackend.cpp          pluckerblobbackend.h
            pluckerfetcher.cpp              pluckerfetcher.h
            pluckerchannel.cpp              pluckerchannel.h
            pluckerchannelserializer.cpp    pluckerchannelserializer.h
            pluckersettingswidget.cpp       pluckersettingswidget.h
            pluckerchanneleditor.cpp        pluckerchanneleditor.h
        INSTALL_NAMESPACE "wildpalms/plugins"
    )
    target_include_directories(wildpalms_plucker_v2
        PRIVATE
            ${CMAKE_SOURCE_DIR}/src
    )
    # See calendar plugin's CMakeLists for why this BEFORE include is
    # required (Kalburator::Sync ordering vs WildPalmsCore's legacy
    # ::Sync include).
    target_include_directories(wildpalms_plucker_v2 BEFORE
        PRIVATE
            $<TARGET_PROPERTY:Kalburator::Sync,INTERFACE_INCLUDE_DIRECTORIES>
    )
    target_link_libraries(wildpalms_plucker_v2
        PRIVATE
            WildPalmsCore
            WildPalmsRuntime
            KF6::CoreAddons
            KF6::I18n
            KF6::WidgetsAddons
            Qt::Widgets
            Kalburator::Sync
    )
    if(NOT WILDPALMS_INSTALLED)
        target_compile_definitions(wildpalms_plucker_v2 PRIVATE
            PLUCKER_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
        )
    endif()
else ()
    kcoreaddons_add_plugin(wildpalms_plucker
        SOURCES
            pluckerconduit.cpp
            pluckerconduit.h
            pluckerview.cpp
            pluckerview.h
            pluckerchanneldialog.cpp
            pluckerchanneldialog.h
            pluckerconfig.cpp
            pluckerconfig.h
            pluckerchannel.cpp
            pluckerchannel.h
        INSTALL_NAMESPACE "wildpalms/conduits"
    )
    target_link_libraries(wildpalms_plucker
        WildPalmsCore
        KF6::CoreAddons
        KF6::I18n
        KF6::WidgetsAddons
        Qt::Widgets
    )
    if(NOT WILDPALMS_INSTALLED)
        target_compile_definitions(wildpalms_plucker PRIVATE
            PLUCKER_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
        )
    endif()
endif ()

# Install Plucker data for AppImage / system install (both V1 and V2 use it)
install(DIRECTORY parser/ DESTINATION share/wildpalms/plucker/parser
    FILES_MATCHING PATTERN "*.py")
install(DIRECTORY viewer/ DESTINATION share/wildpalms/plucker/viewer
    FILES_MATCHING PATTERN "*.prc")
