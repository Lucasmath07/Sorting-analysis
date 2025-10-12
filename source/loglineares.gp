# Define o formato de saída para arquivos PNG
set terminal pngcairo size 1024,768 enhanced font "Verdana,10"

# Configurações gerais dos gráficos
set xlabel "Tamanho da Amostra (n)"
set ylabel "Tempo Médio (ms)"
set grid
set key top left

#Gráficos para o cenário all_random
print "Gerando graficos para o cenario all_random"

data_file = "loglinear_output_all_random.dat"

# Gráfico dos algoritmos loglineares
set output 'output_all_random_loglineares.png'
set title "Desempenho O(n log n) - Dados Aleatorios"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"

#Gráficos para o cenário no_asc
print "Gerando graficos para o cenario no_asc"

data_file = "loglinear_output_no_ascending.dat"

# Gráfico dos algoritmos loglineares
set output 'output_no_asc_loglineares.png'
set title "Desempenho O(n log n) - Dados não crescentes"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"

#Gráficos para o cenário no_desc
print "Gerando graficos para o cenario no_desc"

data_file = "loglinear_output_no_descending.dat"

# Gráfico dos algoritmos loglineares
set output 'output_no_desc_loglineares.png'
set title "Desempenho O(n log n) - Dados não decrescentes"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"

#Gráficos para o cenário sorted_25
print "Gerando graficos para o cenario sorted_25"

data_file = "loglinear_output_sorted_25%.dat"

# Gráfico dos algoritmos loglineares
set output 'sorted_25_loglineares.png'
set title "Desempenho O(n log n) - Dados 25% ordenados"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"

#Gráficos para o cenário sorted_50
print "Gerando graficos para o cenario sorted_50"

data_file = "loglinear_output_sorted_50%.dat"

# Gráfico dos algoritmos loglineares
set output 'sorted_50_loglineares.png'
set title "Desempenho O(n log n) - Dados 50% ordenados"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"

#Gráficos para o cenário sorted_75
print "Gerando graficos para o cenario sorted_75"

data_file = "loglinear_output_sorted_75%.dat"

# Gráfico dos algoritmos loglineares
set output 'sorted_75_loglineares.png'
set title "Desempenho O(n log n) - Dados 75% ordenados"

set logscale y

plot data_file using 1:($2*1000) with linespoints title "Radix Sort", \
     ""        using 1:($3*1000) with linespoints title "Shell Sort", \
     ""        using 1:($4*1000) with linespoints title "Merge Sort", \
     ""        using 1:($5*1000) with linespoints title "Quick Sort"


print "Script finalizado!"