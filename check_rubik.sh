shuffle=`python3 shuffle_rubik.py -len 25`

echo $shuffle

./rubik "$shuffle"