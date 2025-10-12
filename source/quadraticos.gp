# Define o formato de saída para arquivos PNG
set terminal pngcairo size 1024,768 enhanced font "Verdana,10"

# Configurações gerais dos gráficos
set xlabel "Tamanho da Amostra (n)"
set ylabel "Tempo Médio (ms)"
set grid
set key top left

#GRÁFICOS PARA O CENÁRIO ALL_RANDOM
print "Gerando graficos para o cenario all_random"

data_file = "quadraticos_output_all_random.dat"
set output 'quadraticos_all_random.png'
set title "Desempenho O(n^2) - Dados Aleatorios"
set logscale y
plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"

#GRÁFICOS PARA O CENÁRIO NO_ASC
print "Gerando graficos para o cenario no_asc"

data_file = "quadraticos_output_no_ascending.dat"

set output 'quadraticos_no_asc.png'
set title "Desempenho O(n^2) - Dados não crescentes"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"

#GRÁFICOS PARA O CENÁRIO NO_DESC
print "Gerando graficos para o cenario no_desc"

data_file = "quadraticos_output_no_descending.dat"

set output 'quadraticos_no_desc.png'
set title "Desempenho O(n^2) - Dados não decrescentes"
set logscale y
plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"


#GRÁFICOS PARA O CENÁRIO SORTED_25
print "Gerando graficos para o cenario sorted_25%"

data_file = "quadraticos_output_sorted_25%.dat"

set output 'sorted_25_quadraticos.png'
set title "Desempenho O(n^2) - Dados 25% ordendos"
set logscale y
plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"


#GRÁFICOS PARA O CENÁRIO SORTED_50
print "Gerando graficos para o cenario sorted_50%"

data_file = "quadraticos_output_sorted_50%.dat"

#Gráfico dos algoritmos quadráticos
set output 'quadraticos_sorted_50.png'
set title "Desempenho O(n^2) - Dados 50% ordenados"
set logscale y
plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"

#GRÁFICOS PARA O CENÁRIO SORTED_75
print "Gerando graficos para o cenario sorted_75%"

data_file = "quadraticos_output_sorted_75%.dat"

#Gráfico dos algoritmos quadráticos
set output 'quadraticos_output_sorted_75%.png'
set title "Desempenho O(n^2) - Dados 75% ordenados"
set logscale y
plot data_file using 1:($2*1000) with linespoints title "Insertion Sort", \
     ""        using 1:($3*1000) with linespoints title "Selection Sort", \
     ""        using 1:($4*1000) with linespoints title "Bubble Sort"
    
print "Script finalizado!"