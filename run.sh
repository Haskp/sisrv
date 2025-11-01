
set -e  

echo "=== Компиляция и запуск hello.c ==="
gcc hello.c -o hello
./hello
echo

echo "=== Компиляция и запуск intro.c ==="
gcc intro.c -o intro -lpthread
./intro
echo

echo "=== Компиляция и запуск nomutex.c ===" 
gcc nomutex.c -o nomutex -lpthread
./nomutex
echo

echo "=== Компиляция и запуск mutex.c ==="  
gcc mutex.c -o mutex -lpthread
./mutex
echo

echo "=== Компиляция и запуск semex.c ==="  
gcc semex.c -o semex -lpthread
./semex
echo

echo "=== Компиляция и запуск condvar.c ===" 
gcc condvar.c -o condvar -lpthread
./condvar
echo

echo "=== Компиляция и запуск scenario_1.c ===" 
gcc scenario_1.c -o scenario1 -lpthread
./scenario1
echo

echo "=== Компиляция и запуск scenario_2.c ===" 
gcc scenario_2.c -o scenario2 -lpthread
./scenario2
echo

echo "=== Компиляция и запуск intsimple.c ===" 
gcc intsimple.c -o intsimple
./intsimple &
PID=$!
echo "intsimple запущен в фоне (PID=$PID)."
echo "Можешь протестировать сигналы: kill -SIGUSR1 $PID или kill -SIGTERM $PID"
sleep 5
kill -SIGINT $PID || true
wait $PID || true
echo

echo "=== Компиляция и запуск resmgr.c ==="  
gcc resmgr.c -o resmgr -lpthread
./resmgr &
SRV=$!
echo "resmgr слушает на порту 8888 (PID=$SRV)"


#./res_client

echo "Останавливаем resmgr (PID=$SRV)"
kill -SIGINT $SRV || true
wait $SRV || true
echo

echo "=== Все задания выполнены ==="
