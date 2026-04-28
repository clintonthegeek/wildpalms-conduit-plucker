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

# In dev builds, point directly at the source tree.
# In installed builds, the plugin resolves data paths at runtime
# relative to the plugin .so location.
if(NOT WILDPALMS_INSTALLED)
    target_compile_definitions(wildpalms_plucker PRIVATE
        PLUCKER_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    )
endif()

# Install Plucker data for AppImage / system install
install(DIRECTORY parser/ DESTINATION share/wildpalms/plucker/parser
    FILES_MATCHING PATTERN "*.py")
install(DIRECTORY viewer/ DESTINATION share/wildpalms/plucker/viewer
    FILES_MATCHING PATTERN "*.prc")
