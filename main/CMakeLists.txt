idf_component_register(
    SRCS "main.c" "player.c" "console.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES freertos log
)
