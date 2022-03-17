shuffle=`python3 shuffle_rubik.py -len 50`

echo $shuffle

./rubik "$shuffle"