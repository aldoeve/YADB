ls
make BUILD=release || exit 1
clear
last=""
while true; do
    ip=$(curl -4 -sf --max-time 5 https://ifconfig.me)
    if [ "$ip" != "$last" ]; then
        clear
        echo "$ip" | ./build/release/bishop || exit 1
        last="$ip"
    fi
    sleep 120
done
