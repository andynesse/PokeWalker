file(GLOB_RECURSE APP_SOURCES "*.cpp")

idf_component_register(
    SRCS ${APP_SOURCES}
    INCLUDE_DIRS
        "."
        "hardware"
        "app"
        "app/events"
        "app/game"
        "app/game/pokemon"
        "app/input"
        "app/steps"
        "app/ui"
        "app/ui/screens"
        "app/ui/sprites"
        "communication"
)
