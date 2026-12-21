# Neural-Network-from-scratch-in-C
Handwritten number prediction neural network written completely from scratch in C without any external libraries!

<h1>How it works?(In Layman terms)</h1>
If you know basics of a neural network you would know that everything in it works on weights and biases. So we first initialize random weights and biases for each neuron and then propogate forward using formulas to calculate each neuron and finally the output then we compare the output to the expected result and propogate backwards using calculus changing each neuron's weights and biases as we go back and then we repeat and with each loop our network gets better and better till we reach the perfect weight and bias values and our model becomes accurate.

<img width="353" height="1008" alt="image" src="https://github.com/user-attachments/assets/e0d3d27a-cb1f-4f32-b7c6-102ae341a2b9" />

As you can see the first few generations are extremely noisy with many wrong predictions!

<img width="383" height="996" alt="image" src="https://github.com/user-attachments/assets/dee42c55-e487-444b-8dea-ca380cbb7565" />

However at later stages the network becomes accurate!

<img width="518" height="490" alt="image" src="https://github.com/user-attachments/assets/bccc43cb-966f-4d61-a6c1-5735756ecfc0" />
<img width="457" height="488" alt="image" src="https://github.com/user-attachments/assets/92113f57-63ce-46d6-be18-c13c99187b51" />

Here's how the prediction looks!

<img width="456" height="491" alt="image" src="https://github.com/user-attachments/assets/776fd974-4513-44b3-9e14-de9f2ab55111" />

However it's very inaccurate partly because the data it's trained on and the input we give is not very structurally similar as the brush strokes are a bit different in my version and the MNIST version. However a major factor for it's inaccuracy is lack of training data.

<h1>CONTROLS:</h1>
* LMB to draw<br>
* RMB to erase<br>
* F to predict<br>
* C to clear<br>

<h1>NOTE:</h1>
Because the dataset was too large for github the executable works on pretrained weights and biases and will directly enter drawing board!

<h1>How to use</h1>
-download source code<br>
-create a folder called build<br>
-inside the build folder run cmake .. <br>
-then run cmake --build . <br>
-run the executable!

<h1>AI Usage:</h1>
AI was used to write the drawing part of the program which uses Raylib!
