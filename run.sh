#! /bin/bash
declare -i t1
declare -i t2
let t1=`(date +%3N)`;
./GenSignal $1 $2 $3 $4 $5

./FFTClient $1
let t2=`(date +%3N)`;
echo $(($t2 - $t1))
python Graph.py $1 


