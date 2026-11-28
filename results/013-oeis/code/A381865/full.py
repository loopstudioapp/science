import sys
sys.setrecursionlimit(10000)
exec(open(sys.argv[1]).read().split('\nfor n in range')[0].split('\nN=int')[0])
n=int(sys.argv[2]); v=a(n); open(sys.argv[3],'w').write(str(v)+'\n'); print(len(str(v)))
