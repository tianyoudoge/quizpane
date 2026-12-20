add_executable(provider_loader_test provider_loader_test.cpp)
target_link_libraries(provider_loader_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core
)
target_compile_definitions(provider_loader_test PRIVATE
    DEMO_PROVIDER_PATH="$<TARGET_FILE:quizpane_provider_demo>"
)
add_dependencies(provider_loader_test quizpane_provider_demo)
add_test(NAME provider_loader_test COMMAND provider_loader_test)

add_executable(attempt_roundtrip_test attempt_roundtrip_test.cpp)
target_link_libraries(attempt_roundtrip_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
add_test(NAME attempt_roundtrip_test COMMAND attempt_roundtrip_test)

add_executable(draft_store_test draft_store_test.cpp)
target_link_libraries(draft_store_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
add_test(NAME draft_store_test COMMAND draft_store_test)

add_executable(provider_response_router_test provider_response_router_test.cpp)
target_link_libraries(provider_response_router_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
add_test(NAME provider_response_router_test COMMAND provider_response_router_test)

add_executable(image_privacy_filter_test image_privacy_filter_test.cpp)
target_link_libraries(image_privacy_filter_test PRIVATE
    quizpane_core ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Gui
)
add_test(NAME image_privacy_filter_test COMMAND image_privacy_filter_test)

add_executable(provider_installer_test provider_installer_test.cpp)
target_link_libraries(provider_installer_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core
)
add_test(NAME provider_installer_test COMMAND provider_installer_test)

add_executable(windows_compatibility_test windows_compatibility_test.cpp)
target_link_libraries(windows_compatibility_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
add_test(NAME windows_compatibility_test COMMAND windows_compatibility_test)
add_test(NAME win7_required_features_test
    COMMAND ${CMAKE_COMMAND}
        -DPOLICY_SCRIPT=${PROJECT_SOURCE_DIR}/cmake/windows7-required-features.cmake
        -P ${CMAKE_CURRENT_SOURCE_DIR}/win7_required_features_test.cmake)

add_executable(running_app_handoff_test running_app_handoff_test.cpp)
target_link_libraries(running_app_handoff_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Network
)
add_test(NAME running_app_handoff_test COMMAND running_app_handoff_test)

add_executable(provider_rpc_smoke provider_rpc_smoke.cpp)
target_link_libraries(provider_rpc_smoke PRIVATE quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)

add_executable(provider_flow_test provider_flow_test.cpp)
target_link_libraries(provider_flow_test PRIVATE quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
target_compile_definitions(provider_flow_test PRIVATE
    DEMO_PROVIDER_PATH="$<TARGET_FILE:quizpane_provider_demo>"
)
add_dependencies(provider_flow_test quizpane_provider_demo)
add_test(NAME provider_flow_test COMMAND provider_flow_test)

add_executable(declarative_provider_flow_test declarative_provider_flow_test.cpp)
target_link_libraries(declarative_provider_flow_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core
)
target_compile_definitions(declarative_provider_flow_test PRIVATE
    DECLARATIVE_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative/content/bank.json"
)
add_test(NAME declarative_provider_flow_test COMMAND declarative_provider_flow_test)

add_executable(declarative_provider_materials_test declarative_provider_materials_test.cpp)
target_link_libraries(declarative_provider_materials_test PRIVATE
    quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core
)
target_compile_definitions(declarative_provider_materials_test PRIVATE
    DECLARATIVE_MATERIALS_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative-materials/content/bank.json"
)
add_test(NAME declarative_provider_materials_test COMMAND declarative_provider_materials_test)

add_executable(material_package_e2e_test material_package_e2e_test.cpp)
target_link_libraries(material_package_e2e_test PRIVATE
    quizpane_provider_host quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
target_compile_definitions(material_package_e2e_test PRIVATE
    DECLARATIVE_MATERIALS_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative-materials/content/bank.json"
)
add_test(NAME material_package_e2e_test COMMAND material_package_e2e_test)

add_executable(bank_validator_test bank_validator_test.cpp)
target_link_libraries(bank_validator_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
target_compile_definitions(bank_validator_test PRIVATE
    DECLARATIVE_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative/content/bank.json"
    DECLARATIVE_MATERIALS_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative-materials/content/bank.json"
)
add_test(NAME bank_validator_test COMMAND bank_validator_test)

add_executable(bank_validator_schema_consistency_test bank_validator_schema_consistency_test.cpp)
target_link_libraries(bank_validator_schema_consistency_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
target_compile_definitions(bank_validator_schema_consistency_test PRIVATE
    DECLARATIVE_PROVIDER_SCHEMA_PATH="${PROJECT_SOURCE_DIR}/schemas/declarative-provider.schema.json"
)
add_test(NAME bank_validator_schema_consistency_test COMMAND bank_validator_schema_consistency_test)

add_executable(practice_page_controller_test
    practice_page_controller_test.cpp
    ../apps/desktop-qt/src/ui/formula_formatter.cpp
    ../apps/desktop-qt/src/app_settings.cpp
    ../apps/desktop-qt/src/ui/practice_page_controller.cpp
    ../apps/desktop-qt/src/ui/practice_tools.cpp
    ../apps/desktop-qt/src/ui/practice_tools.hpp
    ../apps/desktop-qt/src/ui/material_card.cpp
    ../apps/desktop-qt/src/ui/line_icons.cpp
    ../apps/desktop-qt/src/ui/question_navigator.cpp
    ../apps/desktop-qt/src/ui/app_dialogs.cpp
)
target_link_libraries(practice_page_controller_test PRIVATE
    quizpane_provider_host quizpane_core ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME practice_page_controller_test COMMAND practice_page_controller_test)

add_executable(solution_page_controller_test
    solution_page_controller_test.cpp
    ../apps/desktop-qt/src/ui/formula_formatter.cpp
    ../apps/desktop-qt/src/ui/solution_page_controller.cpp
    ../apps/desktop-qt/src/ui/ai_response_format.cpp
    ../apps/desktop-qt/src/ui/math_formula.cpp
    ../apps/desktop-qt/src/ui/material_card.cpp
    ../apps/desktop-qt/src/ui/line_icons.cpp
    ../apps/desktop-qt/src/ui/result_image_preview.cpp
    ../apps/desktop-qt/src/ai/ai_explain_service.cpp
    ../apps/desktop-qt/src/ai/ai_explanation_store.cpp
    ../apps/desktop-qt/src/app_settings.cpp
)
target_link_libraries(solution_page_controller_test PRIVATE
    quizpane_provider_host quizpane_core ${QUIZPANE_QT_PACKAGE}::Network ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME solution_page_controller_test COMMAND solution_page_controller_test)

add_executable(ai_explain_service_test
    ai_explain_service_test.cpp
    ../apps/desktop-qt/src/ai/ai_explain_service.cpp
)
target_link_libraries(ai_explain_service_test PRIVATE
    ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Gui ${QUIZPANE_QT_PACKAGE}::Network)
add_test(NAME ai_explain_service_test COMMAND ai_explain_service_test)

add_executable(ai_explain_multimodal_test
    ai_explain_multimodal_test.cpp
    ../apps/desktop-qt/src/ai/ai_explain_service.cpp
)
target_link_libraries(ai_explain_multimodal_test PRIVATE
    ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Gui ${QUIZPANE_QT_PACKAGE}::Network)
add_test(NAME ai_explain_multimodal_test COMMAND ai_explain_multimodal_test)

add_executable(ai_response_format_test
    ai_response_format_test.cpp
    ../apps/desktop-qt/src/ui/ai_response_format.cpp
    ../apps/desktop-qt/src/ui/math_formula.cpp
)
target_link_libraries(ai_response_format_test PRIVATE ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME ai_response_format_test COMMAND ai_response_format_test)

add_executable(material_card_test
    material_card_test.cpp
    ../apps/desktop-qt/src/ui/material_card.cpp
    ../apps/desktop-qt/src/ui/line_icons.cpp
)
target_link_libraries(material_card_test PRIVATE ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME material_card_test COMMAND material_card_test)

add_executable(question_navigator_test
    question_navigator_test.cpp
    ../apps/desktop-qt/src/ui/question_navigator.cpp
)
target_link_libraries(question_navigator_test PRIVATE ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME question_navigator_test COMMAND question_navigator_test)

add_executable(result_image_preview_test
    result_image_preview_test.cpp
    ../apps/desktop-qt/src/ui/result_image_preview.cpp
)
target_link_libraries(result_image_preview_test PRIVATE ${QUIZPANE_QT_PACKAGE}::Widgets)
add_test(NAME result_image_preview_test COMMAND result_image_preview_test)

add_executable(browser_protocol_test
    browser_protocol_test.cpp
    ../apps/desktop-qt/src/browser/browser_protocol.cpp
)
target_link_libraries(browser_protocol_test PRIVATE ${QUIZPANE_QT_PACKAGE}::Core)
add_test(NAME browser_protocol_test COMMAND browser_protocol_test)

add_test(
    NAME win7_ocr_patch_test
    COMMAND ${CMAKE_COMMAND}
        -DPATCH_SCRIPT=${PROJECT_SOURCE_DIR}/cmake/win7-ocr/portable-tesseract.cmake
        -DTEST_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/win7-ocr-patch-test
        -P ${CMAKE_CURRENT_SOURCE_DIR}/win7_ocr_patch_test.cmake)

if(WIN32)
    # Not registered with CTest: the packaging script runs this executable from
    # the final deployment directory. Qt 5 validates the bundled OpenSSL DLLs;
    # Qt 6 validates the deployed Schannel plugin.
    add_executable(windows_tls_runtime_probe windows_tls_runtime_probe.cpp)
    target_link_libraries(windows_tls_runtime_probe PRIVATE
        ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Network)
endif()

if(TARGET question_maker_engine)
    add_executable(studio_review_ui_test
        studio_review_ui_test.cpp
        ../apps/bank-studio/src/studio_window.cpp
        ../apps/bank-studio/src/studio_window.hpp
        ../apps/bank-studio/src/ui/mineru_settings_dialog.cpp
        ../apps/bank-studio/src/ui/source_row_widget.cpp
        ../apps/bank-studio/src/ui/styled_dropdown.cpp
        ../apps/bank-studio/src/review/review_image_utils.cpp
        ../apps/bank-studio/src/review/review_page_controller.cpp
        ../apps/bank-studio/resources/resources.qrc
    )
    set_target_properties(studio_review_ui_test PROPERTIES AUTORCC TRUE)
    target_link_libraries(studio_review_ui_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Widgets)
    add_test(NAME studio_review_ui_test COMMAND studio_review_ui_test)

    add_executable(review_draft_bank_test review_draft_bank_test.cpp)
    target_link_libraries(review_draft_bank_test PRIVATE
        question_maker_engine quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
    target_compile_definitions(review_draft_bank_test PRIVATE
        DECLARATIVE_BANK_PATH="${PROJECT_SOURCE_DIR}/schemas/examples/declarative/content/bank.json"
    )
    add_test(NAME review_draft_bank_test COMMAND review_draft_bank_test)

    add_executable(document_extractor_test document_extractor_test.cpp)
    target_link_libraries(document_extractor_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Gui)
    target_compile_definitions(document_extractor_test PRIVATE
        DOCUMENT_EXTRACTOR_OCR_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/fixtures/ocr-scan-fixture.pdf"
    )
    if(QUIZPANE_ENABLE_TESSERACT_OCR)
        target_compile_definitions(document_extractor_test PRIVATE
            DOCUMENT_EXTRACTOR_HAS_OCR=1)
    endif()
    add_test(NAME document_extractor_test COMMAND document_extractor_test)

    add_executable(rule_based_generator_test rule_based_generator_test.cpp)
    target_link_libraries(rule_based_generator_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
    add_test(NAME rule_based_generator_test COMMAND rule_based_generator_test)

    add_executable(mineru_output_adapter_test mineru_output_adapter_test.cpp)
    target_link_libraries(mineru_output_adapter_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
    target_compile_definitions(mineru_output_adapter_test PRIVATE
        MINERU_LAYOUT_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/fixtures/mineru-layout-fixture.json"
    )
    add_test(NAME mineru_output_adapter_test COMMAND mineru_output_adapter_test)

    add_executable(mineru_client_test mineru_client_test.cpp)
    target_link_libraries(mineru_client_test PRIVATE
        question_maker_engine ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Network)
    add_test(NAME mineru_client_test COMMAND mineru_client_test)

    add_executable(embedded_answer_test embedded_answer_test.cpp)
    target_link_libraries(embedded_answer_test PRIVATE
        question_maker_engine quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
    add_test(NAME embedded_answer_test COMMAND embedded_answer_test)

    add_executable(duplicate_question_number_test duplicate_question_number_test.cpp)
    target_link_libraries(duplicate_question_number_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
    add_test(NAME duplicate_question_number_test COMMAND duplicate_question_number_test)

    # Manual regression harness for real paired PDFs. Callers provide the PDFs and an
    # isolated output directory, so it is intentionally not registered with CTest.
    add_executable(pdf_regression_harness pdf_regression_harness.cpp)
    target_link_libraries(pdf_regression_harness PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)

    # Same rationale as above: real exam papers are third-party copyrighted material and
    # are not shipped with the repo, so this harness stays out of CTest. The synthetic
    # fixture in mineru_output_adapter_test covers the structural contract.
    add_executable(mineru_regression_harness mineru_regression_harness.cpp)
    target_link_libraries(mineru_regression_harness PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)

    add_executable(generation_workflow_test generation_workflow_test.cpp)
    target_link_libraries(generation_workflow_test PRIVATE
        question_maker_engine quizpane_provider_host ${QUIZPANE_QT_PACKAGE}::Core)
    target_compile_definitions(generation_workflow_test PRIVATE
        MINERU_ANSWER_LAYOUT_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/fixtures/mineru-answer-layout-fixture.json"
    )
    add_test(NAME generation_workflow_test COMMAND generation_workflow_test)

if(QUIZPANE_ENABLE_DIAGNOSTIC_LOGGING OR QUIZPANE_ENABLE_PROD_DIAGNOSTICS)
    add_executable(diagnostic_logger_test diagnostic_logger_test.cpp)
    target_link_libraries(diagnostic_logger_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
    add_test(NAME diagnostic_logger_test COMMAND diagnostic_logger_test)
    add_executable(diagnostic_crash_test diagnostic_crash_test.cpp)
    target_link_libraries(diagnostic_crash_test PRIVATE quizpane_core ${QUIZPANE_QT_PACKAGE}::Core)
    add_test(NAME diagnostic_crash_test COMMAND diagnostic_crash_test)
    add_executable(feedback_report_test feedback_report_test.cpp)
    target_link_libraries(feedback_report_test PRIVATE
        quizpane_core ${QUIZPANE_QT_PACKAGE}::Core ${QUIZPANE_QT_PACKAGE}::Network)
    add_test(NAME feedback_report_test COMMAND feedback_report_test)
endif()
endif()
