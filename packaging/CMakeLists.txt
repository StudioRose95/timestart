include(InstallRequiredSystemLibraries)

set(CPACK_PACKAGE_NAME "timestart")
set(CPACK_PACKAGE_VENDOR "Timestart")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Servicio y herramienta CLI timestart")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")

if(WIN32)
    # Genera el instalador .exe (NSIS) y un .zip portable
    set(CPACK_GENERATOR "NSIS;ZIP")
    set(CPACK_NSIS_DISPLAY_NAME "Timestart")
    set(CPACK_NSIS_PACKAGE_NAME "Timestart")
    
    # Agrega la carpeta bin al PATH de Windows automáticamente
    set(CPACK_NSIS_MODIFY_PATH ON)

    # Registra e inicia el servicio de Windows al instalar el .exe
    set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
        ExecWait '\\\"$INSTDIR\\\\maintain\\\\postinst.bat\\\"'
    ")

    # Detiene y elimina el servicio al desinstalar
    set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
        ExecWait '\\\"$INSTDIR\\\\maintain\\\\prerm.bat'
    ")

elseif(APPLE)
    set(CPACK_GENERATOR "TGZ;DragNDrop")
    install(
        "macos/postinst"
        "macos/prerm"
        )

elseif(UNIX AND NOT ANDROID)
    set(CPACK_GENERATOR "DEB;RPM;TGZ")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Tu Nombre <tu@email.com>")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

    # Scripts de control para habilitar/detener el servicio en .deb
    set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA
        "linux/postinst"
        "linux/prerm"
    )

    set(CPACK_RPM_PACKAGE_SUMMARY "Servicio y herramienta CLI timestart")
    set(CPACK_RPM_PACKAGE_LICENSE "GNU")
elseif(BFS)
    set(CPACK_GENERATOR "ZIP;TGZ")
    if(WIN32)
        install(
            windows/postinst
            windows/prerm
            windows/postinst-bfs-user
            windows/prerm-bfs-user
        )
    elseif(UNIX || NOT ANDROID)
        install(
            linux/postinst
            linux/prerm
            linux/postinst-bfs-user
            linux/prerm-bfs-user
            linux/timestart.service    
        )
    elseif(APPLE)
        install(
            macos/postinst
            macos/prerm
            macos/postinst-bfs-user
            macos/prerm-bfs-user
        )
    endif()
else()
    message(FATAL_ERROR "timestart not supported on distination machine.")
endif()