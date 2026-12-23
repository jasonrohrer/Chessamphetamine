steamcmd \
    +@sSteamCmdForcePlatformType windows \
    +force_install_dir "$HOME/CA_Windows" \
    +login "jasonrohrergames" \
    +app_update 4109570 validate \
    +app_status 4109570 \
    +app_info_print 4109570 \
    +quit
