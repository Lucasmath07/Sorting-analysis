# Define o formato de saída para arquivos PNG
set terminal pngcairo size 1024,768 enhanced font "Verdana,10"

# Configurações gerais dos gráficos
set xlabel "Tamanho da Amostra (n)"
set ylabel "Tempo Médio (ms)"
set grid
set key top left

#GRÁFICOS PARA O CENÁRIO ALL_RANDOM
print "Gerando graficos para o cenario all_random"

data_file = "output_all_random.dat"

#Gráfico dos algoritmos quadráticos
set output 'all_random_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"
