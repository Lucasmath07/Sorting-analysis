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

#GRÁFICOS PARA O CENÁRIO NO_ASC
print "Gerando graficos para o cenario no_asc"

data_file = "output_all_random.dat"

#Gráfico dos algoritmos quadráticos
set output 'no_asc_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"

#GRÁFICOS PARA O CENÁRIO NO_DESC
print "Gerando graficos para o cenario no_desc"

data_file = "output_no_descending.dat"

#Gráfico dos algoritmos quadráticos
set output 'no_desc_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"


#GRÁFICOS PARA O CENÁRIO SORTED_25
print "Gerando graficos para o cenario sorted_25%"

data_file = "output_sorted_25%.dat"

#Gráfico dos algoritmos quadráticos
set output 'sorted_25_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"

#Gráfico dos algoritmos quadráticos
set output 'no_desc_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"


#GRÁFICOS PARA O CENÁRIO SORTED_50
print "Gerando graficos para o cenario sorted_50%"

data_file = "output_sorted_50%.dat"

#Gráfico dos algoritmos quadráticos
set output 'sorted_75_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"

#GRÁFICOS PARA O CENÁRIO SORTED_75
print "Gerando graficos para o cenario sorted_75%"

data_file = "output_sorted_75%.dat"

#Gráfico dos algoritmos quadráticos
set output 'sorted_75_quadraticos.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
plot data_file using 1:2 with linespoints title "Insertion Sort", \
     ""        using 1:3 with linespoints title "Selection Sort", \
     ""        using 1:4 with linespoints title "Bubble Sort"
    
print "Script finalizado!"