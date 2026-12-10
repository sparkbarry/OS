savedcmd_lab8.mod := printf '%s\n'   lab8.o | awk '!x[$$0]++ { print("./"$$0) }' > lab8.mod
