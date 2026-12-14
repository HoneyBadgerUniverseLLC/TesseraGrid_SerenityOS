serenity_component(TesseraGrid RECOMMENDED TARGETS TesseraGrid)
set(SOURCES src/main.cpp src/engine.c)
serenity_app(TesseraGrid ICON app-tesseragrid)
target_link_libraries(TesseraGrid PRIVATE LibCore LibGfx LibGUI LibMain)
