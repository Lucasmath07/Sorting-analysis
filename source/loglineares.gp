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

# Gráfico dos algoritmos loglineares
set output 'all_random_loglineares.png'
set title "Desempenho O(n log n) - Dados Aleatorios"

set logscale y

plot data_file using 1:2 with linespoints title "Radix Sort", \
     ""        using 1:3 with linespoints title "Shell Sort", \
     ""        using 1:4 with linespoints title "Merge Sort", \
     ""        using 1:5 with linespoints title "Quick Sort"

# --- ADICIONE AQUI BLOCOS PARA OS OUTROS CENÁRIOS ---
# Exemplo para o cenário 'sorted':
#
# print ">>> Gerando graficos para o cenario 'sorted'..."
# data_file = "output_sorted.dat"
# set output 'sorted_quadraticos.png'
# set title "Desempenho O(n^2) - Dados Ordenados"
# plot data_file using 1:3 w lp title "Insertion", "" using 1:4 w lp title "Selection", "" using 1:5 w lp title "Bubble"
#
# set output 'sorted_rapidos.png'
# set title "Desempenho O(n log n) - Dados Ordenados"
# plot data_file using 1:2 w lp title "Radix", "" using 1:6 w lp title "Shell", "" using 1:7 w lp title "Merge", "" using 1:8 w lp title "Quick"


print ">>> Script finalizado!"