import sys
import random
import argparse

parser = argparse.ArgumentParser(description='Creates random moves for rubik')
parser.add_argument('-len', action='store', default='25', type=int,
                     help='Number of moves (default: 25)')

args = parser.parse_args()
size = args.len

moves = ['U', 'D', 'L', 'R', 'F', 'B']
modifiers = ["", '2', "'"]
#final_string = "\""
final_string = ""

for i in range(size):
  final_string = final_string + moves[random.randint(0, 5)] + modifiers[random.randint(0, 2)] + " "

#final_string = final_string + "\""

f = open("shuffles.txt", "a")
f.write(f"{final_string}\n\n")
f.close()

print(final_string)