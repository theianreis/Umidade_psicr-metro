# Arduino Psychrometer — Experimental Psychrometric Data Acquisition System

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-F5822A?style=for-the-badge&logo=platformio&logoColor=white)
![NumPy](https://img.shields.io/badge/NumPy-013243?style=for-the-badge&logo=numpy&logoColor=white)
![Pandas](https://img.shields.io/badge/Pandas-150458?style=for-the-badge&logo=pandas&logoColor=white)
![Jupyter](https://img.shields.io/badge/Jupyter-F37626?style=for-the-badge&logo=jupyter&logoColor=white)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

## 1. Sobre o projeto

Este projeto, desenvolvido por **Naomi Sales Bezerra** e **Ian Reis Araújo da Silva**, apresenta a construção de um sistema experimental para aquisição, processamento e análise de dados psicrométricos utilizando Arduino, sensor DHT22 e termistor NTC.

O sistema tem como finalidade investigar o comportamento das propriedades termodinâmicas do ar úmido em diferentes condições de temperatura e umidade, considerando os fenômenos de transferência de calor e massa, evaporação e resfriamento evaporativo.

A metodologia experimental contempla a comparação entre três abordagens:

- Sistema eletrônico de aquisição de dados utilizando DHT22 e NTC;
- Psicrômetro convencional ventilado por rotação manual;
- Dados meteorológicos externos disponibilizados pelo Climatempo.

O projeto integra conceitos de física experimental, termodinâmica, engenharia térmica, instrumentação eletrônica, sistemas embarcados e análise computacional de dados utilizando Python.

## Autores

- **Naomi Sales Bezerra**
- **Ian Reis Araújo da Silva**

## 2. Objetivos

### Objetivo geral

Desenvolver e avaliar um sistema experimental de medição das propriedades psicrométricas do ar utilizando sensores eletrônicos de baixo custo e ferramentas computacionais para análise de dados.

### Objetivos específicos

- Medir a temperatura de bulbo seco e de bulbo úmido.
- Determinar a umidade relativa por meio de equações psicrométricas.
- Comparar a umidade calculada com a leitura direta do DHT22.
- Comparar os resultados do sistema eletrônico com os do psicrômetro manual.
- Investigar a influência das diferentes condições do chuveiro sobre as propriedades do ar.
- Implementar rotinas de limpeza, processamento e visualização de dados utilizando Python.
- Analisar as diferenças entre os métodos experimentais e a referência meteorológica externa.

## 3. Fundamentação teórica

### 3.1. Psicrometria

A psicrometria é o ramo da termodinâmica que estuda as propriedades físicas e termodinâmicas das misturas de ar seco e vapor de água.

As principais propriedades investigadas neste projeto são:

- Temperatura de bulbo seco;
- Temperatura de bulbo úmido;
- Pressão parcial de vapor;
- Pressão de saturação do vapor;
- Umidade relativa do ar;
- Depressão psicrométrica.

### 3.2. Resfriamento evaporativo

O funcionamento do psicrômetro fundamenta-se no processo de evaporação da água presente no revestimento do bulbo úmido.

A evaporação demanda energia térmica, provocando a redução da temperatura do sensor. A intensidade desse fenômeno depende das condições de temperatura, umidade e circulação do ar.

A depressão psicrométrica é definida por:

$$
\Delta T=T_{bs}-T_{bu}
$$

À medida que o ar se aproxima da saturação, a diferença entre as temperaturas dos bulbos tende a diminuir.

### 3.3. Pressão de saturação do vapor de água

A pressão de saturação é determinada pela expressão apresentada na FAO-56:

$$
P_{sat}(T)=0.6108\exp\left(\frac{17.27T}{T+237.3}\right)
$$

Em que a temperatura é expressa em °C e a pressão em kPa.

### 3.4. Equação psicrométrica

A pressão parcial do vapor de água é estimada por:

$$
P_v=P_{sat}(T_{bu})-AP(T_{bs}-T_{bu})
$$

Sendo:

- $P_v$: pressão parcial do vapor de água;
- $P_{sat}$: pressão de saturação;
- $A$: coeficiente psicrométrico;
- $P$: pressão atmosférica;
- $T_{bs}$: temperatura de bulbo seco;
- $T_{bu}$: temperatura de bulbo úmido.

### 3.5. Umidade relativa

A umidade relativa do ar é determinada pela expressão:

$$
UR=100\frac{P_v}{P_{sat}(T_{bs})}
$$

Para o processamento dos dados experimentais, foram adotados os seguintes parâmetros:

| Parâmetro | Valor |
|---|---:|
| Pressão atmosférica de referência | 101,325 kPa |
| Coeficiente psicrométrico adotado | 0,000662 °C⁻¹ |

Esses parâmetros foram adotados como referência de cálculo, não tendo sido determinados experimentalmente.

## 4. Instrumentação eletrônica

### 4.1. Componentes

| Componente | Aplicação |
|---|---|
| Arduino | Aquisição e processamento de dados |
| DHT22 | Temperatura de bulbo seco e umidade relativa |
| Termistor NTC | Temperatura de bulbo úmido |
| Ventilador | Circulação de ar sobre os sensores |
| Material absorvente umedecido | Resfriamento evaporativo |
| Psicrômetro manual | Comparação experimental |

### 4.2. Sensor DHT22
<p align="center">
  <img src="images\DH22.png" width="300">
  <br>
  <em>Figura 1 – Sensor DHT22 e sua pinagem.</em>
</p>

O DHT22 é responsável pela medição digital da temperatura ambiente e da umidade relativa do ar.

A leitura de temperatura é utilizada como temperatura de bulbo seco, enquanto a umidade relativa medida diretamente pelo sensor é utilizada para comparação com a estimativa psicrométrica.

### 4.3. Termistor NTC
<p align="center">
  <img src="images\termistor.png" width="300">
  <br>
  <em>Figura 2 – Sensor NTC.</em>
</p>

O termistor NTC apresenta uma redução da resistência elétrica com o aumento da temperatura.

Seu comportamento pode ser representado pelo modelo Beta:

$$
R(T)=R_0\exp\left[B\left(\frac{1}{T}-\frac{1}{T_0}\right)\right]
$$

As temperaturas nessa expressão são representadas em kelvin.

No sistema experimental, o NTC é empregado na determinação da temperatura de bulbo úmido, submetido ao processo de resfriamento evaporativo.

## 5. Metodologia experimental

O experimento foi realizado em Ilhéus, Bahia, em 2 de dezembro de 2026, em um ambiente interno submetido a diferentes condições de funcionamento do chuveiro.

### Condições experimentais

| Etapa | Condição | Janela de análise |
|---|---|---:|
| 01 | Chuveiro desligado | 5 min |
| 02 | Água fria | 5 min |
| 03 | Água morna | 5 min |
| 04 | Água quente | 5 min |

### Sistema de ventilação

Na montagem eletrônica, foi utilizado um ventilador Mondial Super Power de seis pás, operando na velocidade 1 e posicionado a 60 cm dos sensores.

No psicrômetro manual, a circulação de ar foi promovida pelo movimento de rotação dos sensores.

A velocidade local do ar não foi medida experimentalmente.

## 6. Aquisição e processamento dos dados

### 6.1. Aquisição com Arduino

Os registros provenientes do DHT22 são disponibilizados por comunicação serial, contendo:

- Tempo experimental;
- Temperatura de bulbo seco;
- Umidade relativa do ar.

Os registros de temperatura do NTC são incorporados à análise computacional de acordo com a condição experimental e o minuto correspondente.

### 6.2. Pipeline de processamento

O tratamento dos dados é realizado em Python, contemplando as seguintes etapas:

1. Importação dos arquivos de aquisição.
2. Identificação das sessões experimentais.
3. Limpeza e validação dos registros.
4. Seleção das leituras nos minutos de 1 a 5.
5. Identificação de dados ausentes.
6. Integração das temperaturas de bulbo seco e úmido.
7. Cálculo das propriedades psicrométricas.
8. Comparação entre os métodos experimentais.
9. Geração de tabelas e gráficos.

### 6.3. Bibliotecas utilizadas

| Biblioteca | Finalidade |
|---|---|
| NumPy | Operações matemáticas e numéricas |
| Pandas | Estruturação e tratamento de dados |
| Matplotlib | Visualização científica |
| Regex | Extração dos registros seriais |
| Pathlib | Gerenciamento dos arquivos experimentais |

## 7. Análise computacional

A análise é organizada em três séries principais:

| Série | Origem |
|---|---|
| Referência externa | Dados meteorológicos do Climatempo |
| Automatizada | Temperaturas do DHT22 e NTC |
| Psicrômetro manual | Sensores ventilados por rotação |

A leitura direta de umidade do DHT22 constitui uma referência adicional para comparação com a estimativa psicrométrica da montagem eletrônica.

São investigadas as seguintes relações:

- Umidade relativa × tempo;
- Umidade relativa × temperatura de bulbo seco;
- Temperatura de bulbo seco × temperatura de bulbo úmido;
- Depressão psicrométrica × tempo;
- Umidade relativa × depressão psicrométrica;
- Umidade relativa média por condição experimental;
- Desvio relativo em relação à referência externa.

### 7.1. Diferença entre métodos

A diferença entre a umidade estimada e a leitura direta do DHT22 é expressa em pontos percentuais:

$$
D_{UR}=UR_{estimada}-UR_{DHT22}
$$

### 7.2. Desvio relativo

O desvio relativo em relação à referência meteorológica externa é calculado por:

$$
\varepsilon=\left|\frac{UR_{experimental}-UR_{referência}}{UR_{referência}}\right|\times100
$$

A referência meteorológica utilizada corresponde à média de umidade relativa das 18h e 19h, resultando em 73%.

Essa comparação não representa uma calibração dos sensores, pois as condições internas e externas são distintas.

## 8. Resultados experimentais

Os resultados registrados indicam um aumento da umidade relativa do ar durante as condições de funcionamento do chuveiro com água morna e quente.

| Condição | Indicador | Resultado |
|---|---|---|
| Água morna | UR direta do DHT22 | 87,7% → 94,5% |
| Água quente | UR direta do DHT22 | 99,3% → 99,9% |
| Água quente | Depressão psicrométrica manual | 1,2 → 0,3 °C |
| Água quente | UR estimada pelo psicrômetro manual | 91,9% → 98,0% |
| Água fria | Diferença média entre estimativa e leitura do DHT22 | +7,91 p.p. |

A aproximação entre as temperaturas de bulbo seco e úmido durante o ensaio com água quente é consistente com a redução do potencial de resfriamento evaporativo em condições próximas à saturação.

## 9. Limitações experimentais

- Ausência de medição da velocidade local do ar.
- Adoção de pressão atmosférica de referência.
- Ausência de leitura válida do DHT22 no segundo minuto da condição de água fria.
- Diferenças entre as condições ambientais internas e externas.
- Realização das condições experimentais de maneira sequencial.
- Impossibilidade de determinar isoladamente o efeito da ventilação.

## 10. Referências

- FAO. Crop Evapotranspiration — Guidelines for Computing Crop Water Requirements. Irrigation and Drainage Paper 56, Chapter 3 — Meteorological Data.
  https://www.fao.org/4/X0490e/x0490e07.htm
- Climatempo. Previsão do tempo para Ilhéus, Bahia.
  https://www.climatempo.com.br/previsao-do-tempo/cidade/49/ilheus-baa

## 12. Licença

Este projeto está licenciado sob os termos da licença MIT.

Copyright © 2026 Naomi Sales Bezerra e Ian Reis Araújo da Silva.

Consulte o arquivo [LICENSE](LICENSE) para mais informações.