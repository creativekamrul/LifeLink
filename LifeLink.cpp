/*
 LifeLink | C++17, Qt 6.5+ Widgets, Network (password hashing), Sql
 Linux: g++ -std=c++17 LifeLink.cpp -o LifeLink $(pkg-config --cflags --libs Qt6Widgets Qt6Network Qt6Sql)
 Windows: in a Qt MinGW shell with matching compiler, set QTROOT to the Qt kit.
 g++ -std=c++17 -mwindows LifeLink.cpp -I%QTROOT%/include -I%QTROOT%/include/QtCore -I%QTROOT%/include/QtGui -I%QTROOT%/include/QtWidgets -I%QTROOT%/include/QtSql -L%QTROOT%/lib -lQt6Widgets -lQt6Network -lQt6Gui -lQt6Sql -lQt6Core -o LifeLink.exe
 Run LifeLink for local SQLite, or LifeLink --test for isolated checks.
 Explore the demo opens an independent in-memory database with fictional records.
 Map dots are area centers. Click one to change the search origin, click a grouped
 marker to zoom, or select a result and use Center here to inspect its area.
 SQLite is local to this OS account. Use synthetic records for coursework.

 Area centers: https://github.com/nuhil/bangladesh-geocode (districts, upazilas)
 Additional Dhaka locations: https://www.latlong.net/country/bangladesh-19.html
 MIT License (Bangladesh Geocode)
 Copyright (c) 2014 Nuhil Mehdy
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
*/
#include <QtWidgets>
#include <QtNetwork/QPasswordDigestor>
#include <QtSql>
#include <queue>
#include <cmath>


const QStringList groups{"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
const QStringList radii{"5", "10", "20", "50", "100", "250", "700"};

QMap<QString,QPointF> areas;

void loadAreas() {
    const QString data = QString::fromUtf8(R"BD(
Mirpur, Dhaka|23.822350|90.365417
Dhanmondi, Dhaka|23.746466|90.376015
Gabtoli, Dhaka|23.783726|90.344246
Mohakhali, Dhaka|23.777628|90.405449
Uttara, Dhaka|23.873751|90.396454
Lalmatia, Dhaka|23.755613|90.368591
Ashulia, Dhaka|23.899776|90.323082
Tejgaon, Dhaka|23.759739|90.392418
Gulshan, Dhaka|23.797911|90.414391
Demra, Dhaka|23.720881|90.483269
Motijheel, Dhaka|23.733330|90.417458
Karwan Bazar, Dhaka|23.754253|90.393425
Cumilla|23.4682747|91.1788135
Feni|23.023231|91.3840844
Brahmanbaria|23.9570904|91.1119286
Rangamati|22.65561018|92.17541121
Noakhali|22.869563|91.099398
Chandpur|23.2332585|90.6712912
Lakshmipur|22.942477|90.841184
Chattogram|22.335109|91.834073
Cox's Bazar|21.44315751|91.97381741
Khagrachhari|23.119285|91.984663
Bandarban|22.1953275|92.2183773
Sirajganj|24.4533978|89.7006815
Pabna|23.998524|89.233645
Bogura|24.8465228|89.377755
Rajshahi|24.37230298|88.56307623
Natore|24.420556|89.000282
Joypurhat|25.09636876|89.04004280
Chapainababganj|24.5965034|88.2775122
Naogaon|24.83256191|88.92485205
Jashore|23.16643|89.2081126
Satkhira|22.7180905|89.0687033
Meherpur|23.762213|88.631821
Narail|23.172534|89.512672
Chuadanga|23.6401961|88.841841
Kushtia|23.901258|89.120482
Magura|23.487337|89.419956
Khulna|22.815774|89.568679
Bagerhat|22.651568|89.785938
Jhenaidah|23.5448176|89.1539213
Jhalokati|22.6422689|90.2003932
Patuakhali|22.3596316|90.3298712
Pirojpur|22.5781398|89.9983909
Barishal|22.7004179|90.3731568
Bhola|22.685923|90.648179
Barguna|22.159182|90.125581
Sylhet|24.8897956|91.8697894
Moulvibazar|24.482934|91.777417
Habiganj|24.374945|91.41553
Sunamganj|25.0658042|91.3950115
Narsingdi|23.932233|90.71541
Gazipur|24.0022858|90.4264283
Shariatpur|23.2060195|90.3477725
Narayanganj|23.63366|90.496482
Tangail|24.264145|89.918029
Kishoreganj|24.444937|90.776575
Manikganj|23.8602262|90.0018293
Dhaka|23.7115253|90.4111451
Munshiganj|23.5435742|90.5354327
Rajbari|23.7574305|89.6444665
Madaripur|23.164102|90.1896805
Gopalganj|23.0050857|89.8266059
Faridpur|23.6070822|89.8429406
Panchagarh|26.3411|88.5541606
Dinajpur|25.6217061|88.6354504
Lalmonirhat|25.9165451|89.4532409
Nilphamari|25.931794|88.856006
Gaibandha|25.328751|89.528088
Thakurgaon|26.0336945|88.4616834
Rangpur|25.7558096|89.244462
Kurigram|25.805445|89.636174
Sherpur|25.0204933|90.0152966
Mymensingh|24.7465670|90.4072093
Jamalpur|24.937533|89.937775
Netrakona|24.870955|90.727887
Debidwar, Cumilla|23.579748|90.998086
Barura, Cumilla|23.356885|91.040026
Brahmanpara, Cumilla|23.647011|91.095958
Chandina, Cumilla|23.446279|90.944815
Chauddagram, Cumilla|23.221837|91.279694
Daudkandi, Cumilla|23.502938|90.773102
Homna, Cumilla|23.680002|90.811499
Laksam, Cumilla|23.231444|91.104876
Muradnagar, Cumilla|23.678096|90.942812
Nangalkot, Cumilla|23.140252|91.209099
Adarsha Sadar, Cumilla|23.479775|91.156745
Meghna, Cumilla|23.62584|90.690212
Manoharganj, Cumilla|23.13847|91.066707
Sadar Dakkhin, Cumilla|23.388335|91.202211
Titas, Cumilla|23.590906|90.79551
Burichang, Cumilla|23.535183|91.116872
Lalmai, Cumilla|23.297666|91.159441
Chhagalnaiya, Feni|23.020169|91.506511
Feni Sadar, Feni|22.990713|91.415857
Sonagazi, Feni|22.85375|91.396878
Fulgazi, Feni|23.118465|91.441644
Parashuram, Feni|23.202442|91.438492
Daganbhuiyan, Feni|22.972026|91.299971
Brahmanbaria Sadar, Brahmanbaria|23.949931|91.115945
Kasba, Brahmanbaria|23.760868|91.131324
Nasirnagar, Brahmanbaria|24.18226|91.187125
Sarail, Brahmanbaria|24.102509|91.113238
Ashuganj, Brahmanbaria|24.018142|91.018337
Akhaura, Brahmanbaria|23.840669|91.190189
Nabinagar, Brahmanbaria|23.86327|90.979673
Banchharampur, Brahmanbaria|23.780534|90.807323
Bijoynagar, Brahmanbaria|23.99153|91.227368
Rangamati Sadar, Rangamati|22.645122|92.201364
Kaptai, Rangamati|22.462367|92.201663
Kawkhali, Rangamati|22.623489|92.012271
Baghaichhari, Rangamati|23.382807|92.237143
Barkal, Rangamati|22.830959|92.346133
Langadu, Rangamati|22.97009|92.216655
Rajasthali, Rangamati|22.371584|92.244579
Belaichhari, Rangamati|22.257413|92.48314
Jurachhari, Rangamati|22.559309|92.455496
Naniarchar, Rangamati|22.833655|92.072635
Noakhali Sadar, Noakhali|22.808327|91.048709
Companiganj, Noakhali|22.75866|91.300759
Begumganj, Noakhali|22.93091|91.094259
Hatiya, Noakhali|22.348162|91.091405
Subarnachar, Noakhali|22.619235|91.156402
Kabirhat, Noakhali|22.810876|91.199332
Senbag, Noakhali|22.990639|91.212674
Chatkhil, Noakhali|23.053334|90.963723
Sonaimuri, Noakhali|23.026294|91.077832
Haimchar, Chandpur|23.076609|90.617166
Kachua, Chandpur|23.359265|90.882893
Shahrasti, Chandpur|23.205879|90.956917
Chandpur Sadar, Chandpur|23.231752|90.65137
Matlab Dakkhin, Chandpur|23.348151|90.747309
Hajiganj, Chandpur|23.257796|90.837478
Matlab Uttar, Chandpur|23.410135|90.641063
Faridganj, Chandpur|23.144155|90.761904
Lakshmipur Sadar, Lakshmipur|22.911274|90.843898
Kamalnagar, Lakshmipur|22.757436|90.853751
Raipur, Lakshmipur|23.004694|90.731526
Ramgati, Lakshmipur|22.624904|90.922237
Ramganj, Lakshmipur|23.096754|90.872726
Rangunia, Chattogram|22.466178|92.068347
Sitakunda, Chattogram|22.543032|91.656901
Mirsarai, Chattogram|22.80385|91.547561
Patiya, Chattogram|22.293142|91.987421
Sandwip, Chattogram|22.510617|91.457879
Banshkhali, Chattogram|22.017271|91.938099
Boalkhali, Chattogram|22.377295|91.966221
Anwara, Chattogram|22.197574|91.878693
Chandanaish, Chattogram|22.212399|92.06454
Satkania, Chattogram|22.105926|92.059509
Lohagara, Chattogram|21.986074|92.112049
Hathazari, Chattogram|22.526199|91.79785
Fatikchhari, Chattogram|22.755458|91.748867
Raozan, Chattogram|22.519651|91.917279
Karnaphuli, Chattogram|22.287196|91.846012
Coxs Bazar Sadar, Cox's Bazar|21.466115|92.015643
Chakaria, Cox's Bazar|21.741109|92.051734
Kutubdia, Cox's Bazar|21.838007|91.862545
Ukhia, Cox's Bazar|21.228063|92.115336
Maheshkhali, Cox's Bazar|21.607189|91.919559
Pekua, Cox's Bazar|21.815939|91.944745
Ramu, Cox's Bazar|21.438788|92.120364
Teknaf, Cox's Bazar|20.969251|92.237068
Khagrachhari Sadar, Khagrachhari|23.158403|91.998341
Dighinala, Khagrachhari|23.415796|92.059004
Panchhari, Khagrachhari|23.342187|91.924587
Lakkhichhari, Khagrachhari|22.783616|91.931079
Mahalchhari, Khagrachhari|22.983506|92.049455
Manikchhari, Khagrachhari|22.851869|91.82678
Ramgarh, Khagrachhari|22.954037|91.77613
Matiranga, Khagrachhari|23.162685|91.854911
Guimara, Khagrachhari|22.958161|91.922641
Bandarban Sadar, Bandarban|22.065455|92.232666
Alikadam, Bandarban|21.596186|92.403371
Naikkhongchhari, Bandarban|21.471396|92.242977
Rowangchhari, Bandarban|22.199403|92.35191
Lama, Bandarban|21.810288|92.211562
Ruma, Bandarban|22.007778|92.448552
Thanchi, Bandarban|21.642617|92.533262
Belkuchi, Sirajganj|24.29793|89.701479
Chouhali, Sirajganj|24.139446|89.757439
Kamarkhanda, Sirajganj|24.377508|89.64226
Kazipur, Sirajganj|24.67159|89.688907
Rayganj, Sirajganj|24.492211|89.515264
Shahjadpur, Sirajganj|24.162972|89.630721
Sirajganj Sadar, Sirajganj|24.49427|89.68961
Tarash, Sirajganj|24.445375|89.357803
Ullapara, Sirajganj|24.327849|89.518233
Sujanagar, Pabna|23.89783|89.514014
Ishwardi, Pabna|24.080171|89.094338
Bhangura, Pabna|24.238927|89.396387
Pabna Sadar, Pabna|23.994894|89.281122
Bera, Pabna|23.942519|89.657185
Atgharia, Pabna|24.107416|89.282746
Chatmohar, Pabna|24.224102|89.303219
Santhia, Pabna|24.043428|89.5159
Faridpur, Pabna|24.15813|89.449478
Kahaloo, Bogura|24.832509|89.251424
Bogura Sadar, Bogura|24.895399|89.356055
Sariakandi, Bogura|24.878908|89.616563
Shajahanpur, Bogura|24.760217|89.37556
Dupchachia, Bogura|24.882366|89.13984
Adamdighi, Bogura|24.80009|89.059681
Nandigram, Bogura|24.681185|89.227157
Sonatala, Bogura|24.997365|89.51418
Dhunat, Bogura|24.682603|89.550157
Gabtali, Bogura|24.887241|89.46483
Sherpur, Bogura|24.628676|89.422571
Shibganj, Bogura|25.016835|89.306493
Paba, Rajshahi|24.338134|88.590744
Durgapur, Rajshahi|24.468277|88.760895
Mohanpur, Rajshahi|24.554751|88.640786
Charghat, Rajshahi|24.301192|88.775107
Puthia, Rajshahi|24.411487|88.827357
Bagha, Rajshahi|24.205945|88.833999
Godagari, Rajshahi|24.483149|88.414924
Tanore, Rajshahi|24.619859|88.530907
Bagmara, Rajshahi|24.593641|88.809231
Natore Sadar, Natore|24.397098|88.989964
Singra, Natore|24.524408|89.184307
Baraigram, Natore|24.273237|89.149973
Bagatipara, Natore|24.31325|88.947902
Lalpur, Natore|24.199787|88.985719
Gurudaspur, Natore|24.373727|89.205388
Naldanga, Natore|24.506002|88.975608
Akkelpur, Joypurhat|24.933485|89.042027
Kalai, Joypurhat|25.078081|89.19884
Khetlal, Joypurhat|25.02339|89.117669
Panchbibi, Joypurhat|25.204984|89.071865
Joypurhat Sadar, Joypurhat|25.107655|89.021454
Chapainawabganj Sadar, Chapainababganj|24.565342|88.258065
Gomastapur, Chapainababganj|24.858573|88.355447
Nachole, Chapainababganj|24.727063|88.396318
Bholahat, Chapainababganj|24.897217|88.209493
Shibganj, Chapainababganj|24.705016|88.154879
Mahadebpur, Naogaon|24.921842|88.76366
Badalgachhi, Naogaon|24.967452|88.942538
Patnitala, Naogaon|25.077533|88.714593
Dhamoirhat, Naogaon|25.130513|88.824158
Niamatpur, Naogaon|24.830455|88.55021
Manda, Naogaon|24.746305|88.711987
Atrai, Naogaon|24.624783|88.989075
Raninagar, Naogaon|24.711726|89.020149
Naogaon Sadar, Naogaon|24.812014|88.898034
Porsha, Naogaon|24.994976|88.517366
Sapahar, Naogaon|25.119359|88.530716
Manirampur, Jashore|23.006456|89.219861
Abhaynagar, Jashore|23.017704|89.419682
Bagharpara, Jashore|23.24253|89.33539
Chaugachha, Jashore|23.263253|89.023287
Jhikargachha, Jashore|23.068731|89.054285
Keshabpur, Jashore|22.880374|89.231526
Jashore Sadar, Jashore|23.182478|89.218856
Sharsha, Jashore|23.044792|88.941097
Ashashuni, Satkhira|22.519247|89.187432
Debhata, Satkhira|22.596522|89.013463
Kalaroa, Satkhira|22.88034|89.030191
Satkhira Sadar, Satkhira|22.72029|89.038269
Shyamnagar, Satkhira|22.012177|89.180602
Tala, Satkhira|22.739896|89.210591
Kaliganj, Satkhira|22.447436|89.062381
Mujibnagar, Meherpur|23.668042|88.620669
Meherpur Sadar, Meherpur|23.765279|88.661406
Gangni, Meherpur|23.857424|88.770696
Narail Sadar, Narail|23.154939|89.495096
Lohagara, Narail|23.204249|89.62418
Kalia, Narail|23.029248|89.641631
Chuadanga Sadar, Chuadanga|23.589457|88.885448
Alamdanga, Chuadanga|23.729523|88.908246
Damurhuda, Chuadanga|23.592016|88.739782
Jibannagar, Chuadanga|23.442976|88.850265
Kushtia Sadar, Kushtia|23.824477|89.089785
Kumarkhali, Kushtia|23.858176|89.210338
Khoksa, Kushtia|23.810843|89.300404
Mirpur, Kushtia|23.897158|88.986172
Daulatpur, Kushtia|24.03426|88.83554
Bheramara, Kushtia|24.056281|88.981155
Shalikha, Magura|23.347692|89.359268
Sreepur, Magura|23.597662|89.424122
Magura Sadar, Magura|23.451883|89.412427
Mohammadpur, Magura|23.400094|89.550691
Paikgachha, Khulna|22.590067|89.340202
Phultala, Khulna|22.948309|89.454168
Dighalia, Khulna|22.921514|89.553779
Rupsa, Khulna|22.819227|89.636234
Terokhada, Khulna|22.913974|89.655123
Dumuria, Khulna|22.805763|89.398027
Batiaghata, Khulna|22.71334|89.514915
Dacope, Khulna|22.242031|89.526376
Koyra, Khulna|22.077883|89.395057
Fakirhat, Bagerhat|22.742619|89.666103
Bagerhat Sadar, Bagerhat|22.676129|89.762675
Mollahat, Bagerhat|22.884178|89.772989
Sharankhola, Bagerhat|22.063085|89.82172
Rampal, Bagerhat|22.590313|89.651358
Morelganj, Bagerhat|22.483321|89.834225
Kachua, Bagerhat|22.652138|89.873945
Mongla, Bagerhat|22.116537|89.659665
Chitalmari, Bagerhat|22.81114|89.865254
Jhenaidah Sadar, Jhenaidah|23.516387|89.157535
Shailkupa, Jhenaidah|23.663621|89.242619
Harinakundu, Jhenaidah|23.643509|89.07687
Kaliganj, Jhenaidah|23.369595|89.152335
Kotchandpur, Jhenaidah|23.44497|89.001417
Maheshpur, Jhenaidah|23.320172|88.8597
Jhalokathi Sadar, Jhalokati|22.679779|90.192753
Kanthalia, Jhalokati|22.419413|90.102061
Nalchhity, Jhalokati|22.601028|90.27149
Rajapur, Jhalokati|22.549658|90.130944
Bauphal, Patuakhali|22.437347|90.546485
Patuakhali Sadar, Patuakhali|22.334533|90.329315
Dumki, Patuakhali|22.448255|90.37305
Dashmina, Patuakhali|22.250761|90.554286
Kalapara, Patuakhali|21.933709|90.221687
Mirzaganj, Patuakhali|22.355509|90.217406
Galachipa, Patuakhali|22.147805|90.460518
Rangabali, Patuakhali|21.93162|90.430461
Pirojpur Sadar, Pirojpur|22.609202|89.979347
Nazirpur, Pirojpur|22.769937|89.974825
Kawkhali, Pirojpur|22.606251|90.05726
Indurkani, Pirojpur|22.46621|89.965249
Bhandaria, Pirojpur|22.451824|90.019748
Mathbaria, Pirojpur|22.282909|89.94928
Nesarabad (Swarupkathi), Pirojpur|22.721425|90.085644
Barishal Sadar (Kotwali), Barishal|22.714811|90.4096
Bakerganj, Barishal|22.554782|90.390075
Babuganj, Barishal|22.824616|90.312726
Ujirpur, Barishal|22.865749|90.164973
Banaripara, Barishal|22.811187|90.129167
Gaurnadi, Barishal|22.969815|90.242853
Agailjhara, Barishal|22.967643|90.140472
Mehendiganj, Barishal|22.815971|90.519015
Muladi, Barishal|22.955149|90.376
Hijla, Barishal|22.962802|90.551824
Bhola Sadar, Bhola|22.707235|90.63054
Borhanuddin, Bhola|22.485409|90.71538
Charfasson, Bhola|22.044862|90.724599
Daulatkhan, Bhola|22.642087|90.745479
Monpura, Bhola|22.222165|90.943081
Tazumuddin, Bhola|22.452548|90.859818
Lalmohan, Bhola|22.302344|90.77137
Amtali, Barguna|22.146503|90.270037
Barguna Sadar, Barguna|22.12685|90.101696
Betagi, Barguna|22.348185|90.14936
Bamna, Barguna|22.27233|90.057296
Patharghata, Barguna|22.08968|89.959429
Taltali, Barguna|21.967595|90.100588
Balaganj, Sylhet|24.688651|91.829921
Beanibazar, Sylhet|24.849348|92.159571
Bishwanath, Sylhet|24.834708|91.728141
Companiganj, Sylhet|25.079918|91.773099
Fenchuganj, Sylhet|24.693582|91.96304
Golapganj, Sylhet|24.810475|92.018385
Gowainghat, Sylhet|25.081455|91.958958
Jaintapur, Sylhet|25.057995|92.104514
Kanaighat, Sylhet|24.993222|92.219115
Sylhet Sadar, Sylhet|24.94434|91.845862
Zakiganj, Sylhet|24.925317|92.36786
Dakkhin Surma, Sylhet|24.81712|91.877129
Osmaninagar, Sylhet|24.703362|91.731946
Baralekha, Moulvibazar|24.708546|92.176352
Kamalganj, Moulvibazar|24.316852|91.860152
Kulaura, Moulvibazar|24.489965|92.015113
Moulvibazar Sadar, Moulvibazar|24.499397|91.713168
Rajnagar, Moulvibazar|24.565227|91.863523
Sreemangal, Moulvibazar|24.302205|91.699017
Juri, Moulvibazar|24.553922|92.145176
Nabiganj, Habiganj|24.570719|91.548185
Bahubal, Habiganj|24.361388|91.54464
Ajmiriganj, Habiganj|24.553511|91.281394
Baniachong, Habiganj|24.49883|91.366856
Lakhai, Habiganj|24.298515|91.260892
Chunarughat, Habiganj|24.180004|91.515822
Habiganj Sadar, Habiganj|24.350931|91.41578
Madhabpur, Habiganj|24.120358|91.337394
Sunamganj Sadar, Sunamganj|25.053876|91.399982
Shantiganj, Sunamganj|24.91238|91.407776
Bishwambharpur, Sunamganj|25.108884|91.315238
Chhatak, Sunamganj|24.948922|91.614542
Jagannathpur, Sunamganj|24.750168|91.556723
Dowarabazar, Sunamganj|25.071647|91.561195
Tahirpur, Sunamganj|25.129014|91.163696
Dharmapasha, Sunamganj|24.944252|91.0638
Jamalganj, Sunamganj|24.955894|91.203257
Shalla, Sunamganj|24.687471|91.258863
Derai, Sunamganj|24.787423|91.336081
Belabo, Narsingdi|24.101457|90.848732
Manohardi, Narsingdi|24.1608|90.730763
Narsingdi Sadar, Narsingdi|23.869119|90.708023
Palash, Narsingdi|23.95637|90.649908
Raipura, Narsingdi|23.961946|90.872091
Shibpur, Narsingdi|24.027648|90.747013
Kaliganj, Gazipur|23.964818|90.555228
Kaliakair, Gazipur|24.102214|90.265552
Kapasia, Gazipur|24.147795|90.60046
Gazipur Sadar, Gazipur|24.084861|90.424756
Sreepur, Gazipur|24.205809|90.44363
Shariatpur Sadar, Shariatpur|23.218842|90.316701
Naria, Shariatpur|23.305756|90.427662
Zajira, Shariatpur|23.365584|90.323687
Gosairhat, Shariatpur|23.081678|90.456948
Bhedarganj, Shariatpur|23.247739|90.513567
Damudya, Shariatpur|23.1399|90.422641
Araihazar, Narayanganj|23.764323|90.669362
Bandar, Narayanganj|23.640942|90.545506
Narayanganj Sadar, Narayanganj|23.612703|90.469672
Rupganj, Narayanganj|23.812425|90.540029
Sonargaon, Narayanganj|23.674654|90.594301
Basail, Tangail|24.23384|90.040242
Bhuanpur, Tangail|24.477201|89.815889
Delduar, Tangail|24.147509|89.938957
Ghatail, Tangail|24.4737|90.053046
Gopalpur, Tangail|24.572416|89.901816
Madhupur, Tangail|24.650129|90.062281
Mirzapur, Tangail|24.118059|90.107201
Nagarpur, Tangail|24.050627|89.875471
Sakhipur, Tangail|24.306262|90.174861
Tangail Sadar, Tangail|24.259623|89.867051
Kalihati, Tangail|24.359688|89.946736
Dhanbari, Tangail|24.687534|89.933502
Itna, Kishoreganj|24.550933|91.08405
Katiadi, Kishoreganj|24.295219|90.820847
Bhairab, Kishoreganj|24.102211|90.981204
Tarail, Kishoreganj|24.550871|90.890539
Hossainpur, Kishoreganj|24.448328|90.663354
Pakundia, Kishoreganj|24.321489|90.693661
Kuliarchar, Kishoreganj|24.153111|90.886613
Kishoreganj Sadar, Kishoreganj|24.42595|90.783256
Karimganj, Kishoreganj|24.45434|90.896353
Bajitpur, Kishoreganj|24.226622|90.948464
Austagram, Kishoreganj|24.323587|91.122496
Mithamain, Kishoreganj|24.433149|91.110901
Nikli, Kishoreganj|24.338281|90.960938
Harirampur, Manikganj|23.720667|89.945878
Saturia, Manikganj|23.958479|90.001042
Manikganj Sadar, Manikganj|23.836655|90.029953
Ghior, Manikganj|23.874414|89.903882
Shibalay, Manikganj|23.838374|89.810829
Daulatpur, Manikganj|23.956194|89.798638
Singair, Manikganj|23.783363|90.154041
Savar, Dhaka|23.879951|90.280571
Dhamrai, Dhaka|23.938978|90.140803
Keraniganj, Dhaka|23.694331|90.343658
Nawabganj, Dhaka|23.672426|90.160801
Dohar, Dhaka|23.60158|90.108406
Munshiganj Sadar, Munshiganj|23.487467|90.526072
Sreenagar, Munshiganj|23.546373|90.263582
Sirajdikhan, Munshiganj|23.597645|90.358025
Louhajang, Munshiganj|23.46916|90.343532
Gazaria, Munshiganj|23.547226|90.629019
Tongibari, Munshiganj|23.474791|90.452755
Rajbari Sadar, Rajbari|23.717184|89.656064
Goalanda, Rajbari|23.755756|89.765185
Pangsha, Rajbari|23.788992|89.387776
Baliakandi, Rajbari|23.650638|89.551702
Kalukhali, Rajbari|23.741885|89.475278
Madaripur Sadar, Madaripur|23.19122|90.178397
Shibchar, Madaripur|23.3732|90.17595
Kalkini, Madaripur|23.067021|90.28068
Rajoir, Madaripur|23.20208|90.03857
Gopalganj Sadar, Gopalganj|23.060562|89.847674
Kashiani, Gopalganj|23.191313|89.79519
Tungipara, Gopalganj|22.923595|89.902235
Kotalipara, Gopalganj|23.010519|90.020199
Muksudpur, Gopalganj|23.266149|89.915757
Faridpur Sadar, Faridpur|23.597431|89.812724
Alfadanga, Faridpur|23.295135|89.67033
Boalmari, Faridpur|23.398676|89.692422
Sadarpur, Faridpur|23.498412|90.050925
Nagarkanda, Faridpur|23.434332|89.895622
Bhanga, Faridpur|23.3891|90.010002
Char Bhadrasan, Faridpur|23.590051|89.980127
Madhukhali, Faridpur|23.5411|89.611128
Saltha, Faridpur|23.418045|89.800786
Panchagarh Sadar, Panchagarh|26.36478|88.591095
Debiganj, Panchagarh|26.126952|88.717373
Boda, Panchagarh|26.235026|88.618819
Atowari, Panchagarh|26.250817|88.424599
Tentulia, Panchagarh|26.512511|88.430577
Nababganj, Dinajpur|25.42089|89.090557
Birganj, Dinajpur|25.929422|88.625782
Ghoraghat, Dinajpur|25.287333|89.214751
Birampur, Dinajpur|25.379938|88.963402
Parbatipur, Dinajpur|25.619768|88.922969
Bochaganj, Dinajpur|25.786215|88.453324
Kaharole, Dinajpur|25.802457|88.5985
Fulbari, Dinajpur|25.471379|88.900737
Dinajpur Sadar, Dinajpur|25.608209|88.675718
Hakimpur, Dinajpur|25.292767|89.061204
Khansama, Dinajpur|25.871701|88.7646
Birol, Dinajpur|25.646891|88.547226
Chirirbandar, Dinajpur|25.666732|88.783257
Lalmonirhat Sadar, Lalmonirhat|25.878702|89.453362
Kaliganj, Lalmonirhat|25.985613|89.241706
Hatibandha, Lalmonirhat|26.120267|89.143628
Patgram, Lalmonirhat|26.343425|89.01952
Aditmari, Lalmonirhat|25.942959|89.368193
Saidpur, Nilphamari|25.803671|88.920505
Domar, Nilphamari|26.159586|88.825431
Dimla, Nilphamari|26.17311|88.973856
Jaldhaka, Nilphamari|26.031192|88.993622
Kishoreganj, Nilphamari|25.897999|89.033141
Nilphamari Sadar, Nilphamari|25.942046|88.854741
Sadullapur, Gaibandha|25.394855|89.42569
Gaibandha Sadar, Gaibandha|25.350016|89.565615
Palashbari, Gaibandha|25.265065|89.391751
Saghata, Gaibandha|25.125192|89.563451
Gobindaganj, Gaibandha|25.157732|89.369727
Sundarganj, Gaibandha|25.510163|89.561826
Fulchhari, Gaibandha|25.253785|89.653259
Thakurgaon Sadar, Thakurgaon|26.071732|88.463754
Pirganj, Thakurgaon|25.842453|88.367902
Ranishankail, Thakurgaon|25.940768|88.245873
Haripur, Thakurgaon|25.878819|88.154522
Baliadangi, Thakurgaon|26.108197|88.263477
Rangpur Sadar, Rangpur|25.75122|89.150608
Gangachara, Rangpur|25.880151|89.20096
Taraganj, Rangpur|25.783366|89.033312
Badarganj, Rangpur|25.667769|89.054924
Mithapukur, Rangpur|25.57212|89.260919
Pirganj, Rangpur|25.425799|89.274702
Kaunia, Rangpur|25.766381|89.393716
Pirgachha, Rangpur|25.665022|89.422271
Kurigram Sadar, Kurigram|25.827258|89.691464
Nageshwari, Kurigram|25.959922|89.739544
Bhurungamari, Kurigram|26.115526|89.693409
Phulbari, Kurigram|25.94769|89.571724
Rajarhat, Kurigram|25.787414|89.541597
Ulipur, Kurigram|25.689708|89.668734
Chilmari, Kurigram|25.563938|89.71821
Roumari, Kurigram|25.593067|89.828081
Rajibpur, Kurigram|25.444292|89.764208
Sherpur Sadar, Sherpur|24.99084|90.021635
Nalitabari, Sherpur|25.117299|90.1844
Sreebardi, Sherpur|25.164849|89.957134
Nakla, Sherpur|24.957981|90.184785
Jhenaigati, Sherpur|25.182411|90.054143
Fulbaria, Mymensingh|24.586845|90.256158
Trishal, Mymensingh|24.563704|90.410441
Bhaluka, Mymensingh|24.381617|90.353902
Muktagachha, Mymensingh|24.744266|90.205544
Mymensingh Sadar, Mymensingh|24.846137|90.264154
Dhobaura, Mymensingh|25.101224|90.52558
Fulpur, Mymensingh|24.952939|90.352944
Haluaghat, Mymensingh|25.084136|90.352083
Gouripur, Mymensingh|24.756539|90.586149
Gafargaon, Mymensingh|24.393656|90.549927
Ishwarganj, Mymensingh|24.644754|90.599509
Nandail, Mymensingh|24.549474|90.676778
Tarakanda, Mymensingh|24.864131|90.463397
Jamalpur Sadar, Jamalpur|24.842759|90.015241
Melandaha, Jamalpur|24.955993|89.827987
Islampur, Jamalpur|25.075644|89.763064
Dewanganj, Jamalpur|25.267971|89.766309
Sarishabari, Jamalpur|24.721554|89.830614
Madarganj, Jamalpur|24.885109|89.741789
Bakshiganj, Jamalpur|25.214432|89.852166
Barhatta, Netrakona|24.922341|90.885064
Durgapur, Netrakona|25.08907|90.683343
Kendua, Netrakona|24.678043|90.802169
Atpara, Netrakona|24.793959|90.877069
Madan, Netrakona|24.678291|90.966987
Khaliajuri, Netrakona|24.704978|91.121817
Kalmakanda, Netrakona|25.07759|90.857612
Mohanganj, Netrakona|24.827911|91.023361
Purbadhala, Netrakona|24.93402|90.602942
Netrakona Sadar, Netrakona|24.887187|90.738112
Eidgaon, Cox's Bazar|21.555821|92.059158
Madhyanagar, Sunamganj|25.090202|91.013266
Dasar, Madaripur|23.092038|90.160684
Shayestaganj, Habiganj|24.274977|91.406819


)BD");
    for (auto line : data.split('\n', Qt::SkipEmptyParts)) {
        auto f = line.split('|');
        areas.insert(f[0], {f[1].toDouble(), f[2].toDouble()});
    }
}

double distanceKm(QPointF a, QPointF b) {
    auto rad = [](double x){ return qDegreesToRadians(x); };
    double h = qPow(sin(rad(a.x()-b.x())/2),2)
             + cos(rad(a.x())) * cos(rad(b.x())) * qPow(sin(rad(a.y()-b.y())/2),2);
    return 12742 * asin(sqrt(qBound(0., h, 1.)));
}

struct Profile {
    QString name, phone, area, group, last;
    bool donor = false, available = false;
};
struct Match {
    QString name, phone, area;
    double km;
};
struct Request {
    int id, owner;
    QString group, area, phone, note, created;
    bool urgent;
    QString state;
};

void require(bool ok, QString message) {
    if (!ok) throw message;
}
QString mobile(QString s) {
    s.remove(' ').remove('-');
    if (s.startsWith("+880")) s.remove(0,3);
    require(QRegularExpression("^01[3-9][0-9]{8}$").match(s).hasMatch(),
            "Enter a Bangladesh mobile number, e.g. 01XXXXXXXXX.");
    return s;
}
QByteArray digest(QString password, QByteArray salt) {
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256,
            password.toUtf8(), salt, 600000, 32).toHex();
}

// Only this class knows SQL. For a shared installation move it behind
// the API, replace open() and the identity column DDL, then migrate records.
class Store {
    QSqlDatabase db;
    int user = 0;
    QSqlQuery query(QString sql, QVariantList values = {}) {
        QSqlQuery q(db);
        require(q.prepare(sql), "Could not prepare database query.");
        for (auto v : values) q.addBindValue(v);
        require(q.exec(), "Database operation failed. Check the file and try again.");
        return q;
    }
public:
    bool demo=false;
    QSqlDatabase local;
    void open(QString path) {
        db = demo ? QSqlDatabase::addDatabase("QSQLITE","preview") : QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName(path);
        require(db.open(), "Cannot open the local database. Check the Qt SQLite plugin and folder permissions.");
        query("PRAGMA foreign_keys=ON");
        query("PRAGMA busy_timeout=3000");
        query("CREATE TABLE IF NOT EXISTS accounts("
              "id INTEGER PRIMARY KEY, name TEXT NOT NULL, phone TEXT UNIQUE NOT NULL,"
              "salt TEXT NOT NULL, hash TEXT NOT NULL, donor INTEGER NOT NULL,"
              "area TEXT NOT NULL, blood TEXT, last_date TEXT, available INTEGER NOT NULL)");
        query("CREATE TABLE IF NOT EXISTS requests("
              "id INTEGER PRIMARY KEY, owner INTEGER NOT NULL REFERENCES accounts(id),"
              "blood TEXT NOT NULL, area TEXT NOT NULL, phone TEXT NOT NULL, note TEXT,"
              "created TEXT NOT NULL, urgent INTEGER NOT NULL, state TEXT DEFAULT 'Open' NOT NULL)");
    }
    void logout() {
        user=0;
        if(demo) {
            db.close(); db=local; local=QSqlDatabase();
            QSqlDatabase::removeDatabase("preview"); demo=false;
        }
    }
    void preview() {
        local=db;
        demo=true;
        try {
            open(":memory:");
            QStringList names{"Nadia","Amin","Farah","Rafi","Salma","Tanvir","Rima","Adnan","Lamia","Rana","Joya","Kabir"};
            QStringList places{"Mirpur, Dhaka","Gulshan, Dhaka","Dhanmondi, Dhaka","Tejgaon, Dhaka",
                "Uttara, Dhaka","Mohakhali, Dhaka","Gabtoli, Dhaka","Lalmatia, Dhaka","Ashulia, Dhaka",
                "Motijheel, Dhaka","Savar, Dhaka","Dhaka"};
            for(int i=0;i<48;++i) {
                QString blood=groups.at(i/6);
                query("INSERT INTO accounts(name,phone,area,blood,donor,available,salt,hash) VALUES(?,?,?,?,1,1,'','')",
                    {names[i%12]+" (demo)",QString("Demo %1").arg(i+1),places[i%6==0 ? i/6 : (i+i/6)%12],blood});
            }
            auto q=query("INSERT INTO accounts(name,phone,area,donor,available,salt,hash) VALUES('Guest','Demo','Mirpur, Dhaka',0,0,'','') RETURNING id");
            require(q.next(),"Demo unavailable"); user=q.value(0).toInt(); q.finish();
            for(int i=0;i<8;++i)
                post(groups[i],places[i],"Demo",i%2?"Sample request • Evening":"Sample request • Morning",i%3==0);
        } catch(...) {logout();throw;}
    }
    void reopenForTest() {
        logout();
        db.close();
        require(db.open(),"Could not reopen test database");
        query("PRAGMA foreign_keys=ON");
    }
    void login(QString phone, QString password) {
        logout();
        auto q = query("SELECT id,salt,hash FROM accounts WHERE phone=?", {mobile(phone)});
        require(q.next() && digest(password,q.value(1).toByteArray()) == q.value(2).toByteArray(),
                "Incorrect phone number or password.");
        user = q.value(0).toInt();
    }
    Profile profile() {
        auto q = query("SELECT name,phone,area,blood,last_date,donor,available FROM accounts WHERE id=?", {user});
        require(q.next(), "Please sign in.");
        return {q.value(0).toString(), q.value(1).toString(), q.value(2).toString(),
                q.value(3).toString(), q.value(4).toString(), q.value(5).toBool(), q.value(6).toBool()};
    }
    void save(Profile p, QString password = {}) {
        p.phone = mobile(p.phone);
        require(!p.name.trimmed().isEmpty() && p.name.size()<=80, "Enter your name.");
        require(areas.contains(p.area), "Select an area from the list.");
        if (user) require(p.donor == profile().donor, "Account role cannot change.");
        if (p.donor) {
            require(groups.contains(p.group), "Select a blood group.");
            auto date = QDate::fromString(p.last,Qt::ISODate);
            require(p.last.isEmpty() || (date.isValid() && date<=QDate::currentDate()),
                    "Use YYYY-MM-DD for a past donation or leave it empty.");
        }
        require(!query("SELECT id FROM accounts WHERE phone=? AND id<>?", {p.phone,user}).next(),
                "That number is already registered.");
        QVariantList fields{p.name.trimmed(),p.phone,p.area,p.group,p.last,int(p.donor && p.available)};
        if (user) {
            fields << user;
            query("UPDATE accounts SET name=?,phone=?,area=?,blood=?,last_date=?,available=? WHERE id=?",fields);
        } else {
            require(password.size()>=8, "Choose a password of at least 8 characters.");
            auto salt = QUuid::createUuid().toRfc4122().toHex();
            fields << int(p.donor) << QString::fromLatin1(salt) << QString::fromLatin1(digest(password,salt));
            auto q = query("INSERT INTO accounts(name,phone,area,blood,last_date,available,donor,salt,hash)"
                           " VALUES(?,?,?,?,?,?,?,?,?) RETURNING id",fields);
            require(q.next(),"Account creation failed.");
            user = q.value(0).toInt();
        }
    }
    QVector<Match> search(QString group, QString area, int radius) {
        require(!profile().donor, "Sign in as a recipient.");
        require(groups.contains(group) && areas.contains(area), "Select a blood group and area.");
        auto q = query("SELECT name,phone,area FROM accounts WHERE donor=1 AND available=1 AND blood=?", {group});
        QVector<Match> matches;
        while (q.next()) {
            auto location = q.value(2).toString();
            if (!areas.contains(location)) continue;
            double km = distanceKm(areas.value(area),areas.value(location));
            if (km > radius) continue;
            // Stable insertion by straight-line distance.
            auto pos = matches.end();
            while (pos!=matches.begin() && (pos-1)->km > km) --pos;
            matches.insert(pos, Match{q.value(0).toString(),q.value(1).toString(),location,km});
        }
        return matches;
    }
    void post(QString group, QString area, QString phone, QString note, bool urgent) {
        require(!profile().donor && groups.contains(group) && areas.contains(area),
                "Select a blood group and area as a recipient.");
        require(note.size()<=160, "Keep the note under 161 characters.");
        query("INSERT INTO requests(owner,blood,area,phone,note,created,urgent) VALUES(?,?,?,?,?,?,?)",
              {user,group,area,demo?QString("Demo"):mobile(phone),note.trimmed(),QDateTime::currentDateTimeUtc().toString(Qt::ISODate),int(urgent)});
    }
    QVector<Request> requests(bool history=false) {
        profile();
        std::queue<Request> urgent, normal;
        QString sql="SELECT id,owner,blood,area,phone,note,created,urgent,state FROM requests ";
        auto q = history ? query(sql+"WHERE owner=? AND state<>'Open' ORDER BY id DESC",{user})
                         : query(sql+"WHERE state='Open' ORDER BY id");
        while (q.next()) {
            bool high = q.value(7).toBool();
            (high && !history ? urgent : normal).push({q.value(0).toInt(),q.value(1).toInt(),q.value(2).toString(),
                q.value(3).toString(),q.value(4).toString(),q.value(5).toString(),
                QDateTime::fromString(q.value(6).toString(),Qt::ISODate).toLocalTime().toString("dd MMM yyyy, HH:mm"),high,q.value(8).toString()});
        }
        QVector<Request> rows;
        for (auto queue : {&urgent,&normal})
            while (!queue->empty()) { rows.append(queue->front()); queue->pop(); }
        return rows;
    }
    bool owns(const Request &r) const { return r.owner == user; }
    void closeRequest(int id, bool fulfilled) {
        auto q = query("UPDATE requests SET state=? WHERE id=? AND owner=? AND state='Open'",
                       {fulfilled ? "Fulfilled" : "Cancelled",id,user});
        require(q.numRowsAffected()==1,"Only your own open requests can be closed.");
    }
};

// District outlines simplified and quantized from geoBoundaries BGD ADM2 (2020).
// BBS and OCHA ROAP, https://www.geoboundaries.org/api/current/gbOpen/BGD/ADM2/
// CC BY 3.0 IGO https://creativecommons.org/licenses/by/3.0/igo/
static const char *const outlines[] = {
    "bvJDfm79Qsxvj0LJbvJDfg==",
    "Y2pEV2LdQ05jkUJuYzVBsWOGQUxjFUFUY2ZASmRWPxplyD85ZQpBA2WmQYRltUJzY2pEVw==",
    "b8BDxm/ZRHVvckSqb8BDxg==",
    "Z61EpmfuRSFnS0Y6ZsdFXWetRKY=",
    "ZiRII2UcSCFkhkewY49FXWPoRL5kmETdZVFFSWTJRgJlQ0ZEZZlF92U6Rjtk1EX+ZVdFN2PaRHBmJEJ4ZfBBCGgwQJ9pbUFYaVhCK2aRROVmkkWmZ19Gs2YkSCM=",
    "Y29Fk2ReR6NjWkiuY29Fkw==",
    "aglJT2meSa1pp0p3aVJKbWjxSe5pM0f8aKBGgWfZRctoakPZaMNEO2m3RC9pA0SMafRF2GkZRIpp1URBaX5EDWnKQ75rGkP4axFE+2npRmBqiEduaeVIi2pUSRBqCUlP",
    "ZIhH8WTbSG1kEElAZUlJ6mXbStdkVUuvY4tIu2SIR/E=",
    "b1ZFRG/uRaBwW0a2b79I32+TS1Fum0wtbmxL0279SyxvBEpqbZRJzW8nSIJtukc9bzNGIG8LRYNvVkVE",
    "bg5MZmxxTbBrHExAa0FLoGvVS2prJkrXa4FKHGruSdprXUkuahBIs2pyR+tqyUhGbBlIWGwGSLVsNkiDarFILGq2RxlqG0aGas5F/2thRJVsSER1bJhE2Wy+Rb5rmkW3a1lGEWutRb9svEXObGxGfmzRRqdspEcObDtGpmxTR7dsR0azbKRHIWzpRqtsjkaDbNxGQGy3RR5s5UVvba5Fdm3eRfBtsUVtbOdFWmw5Q+1sfkO2buFEjm8iRf9to0cXbehH3m8OSIFthEnDbvZKg25GTDttXUxHbURL521FTEhuDkxm",
    "Zv5OB2VyTcZkdkwhZTpLvmUoTEhls0xTZZlMxmW8TFhlNExGZUpLuGSPTAFkW0u7ZWRLU2bqS2VmUkvYZtdMt2ZhS8pnFUt7ZYxLWGXoSt9lvEpGZB1JOWULSEdmk0g0Z05I2mdPSYpmjElmZltKL2aqSl9nIUnoZ7RKYWfoSvJnmUusaChMX2fgTQtnXEz/Z3pOFWb+Tgc=",
    "a05PdGn5Tzxp400baJlMPWmlS45pY0qTapRJAWtESUNqx0nca2ZKL2sbSulrvEt7ayZLmmr/TEFsWE2fa/VO1mtOT3Q=",
    "ZkpQu2WATaVmrk41Z3tOJGdpTQVn4k0aaDhMZmesS7Bn+kr0Z7pKT2caSdlmfUo2ZpdJemd0SXtnVEiiZq1IEWfMRmxokUczaOlIhWiLScJpbkt9aGRMHmi8TMxoLU2oaM5N9mgOTh1omE71aIJPvWfWT5Zn4FADZkpQuw==",
    "cN1QZnC9ULxw6U/5cN1QZg==",
    "ZlZVEGYZVTJmfFWpZg5V12VRVP9lilQVZUtTHWPFUmdlu086ZhZQxGXIUUZmRVH5ZbNSaGWSUw9luVNDZlxSomW3U99mVFRDZeRUtmZWVRA=",
    "bWpu/WzYb81s5HCVa2Rv32t3bylqf24QaxRuHGpObX1qk202aettDmoMbIJpSWxgaiprXGnoanZohmn2aJFpVWgjaW1nrme2Z2hnoWdKaHVmx2gFZgBodGWAZm9k/WY/ZatlpWRiZTdkv2RVY91kuGO0Y0Fi7GIDZGRftmVqW6tmhFntZvxX4GYlVfFmj1W4ZiZVKmaJVQFl8lTEZmJUSGXDU+RmKVOmZmtSpGWsUy9lvVJ8ZlRR92XVUTZn91AKZ9dPpWiYT8JopU7yaB9OHmjYThBoQk2maN9M2GmlTQRp0U9IaRBRMmlMUa1p1lGPadpSA2kNUb9pKVKUaGhSW2iIU4VnAFPsaHtUQWeYVGdoI1TUZz5VdmhIVP5nmFRxaHBUImcKU/RokVOLaHVSWmk/Uplq1FUMaZ1U4mmoVjlokFdfaChYb2ceWHdoLViKaYZWamoGV+dpnFUYavFVJ2kpUehqBFH3aedReGk9UWBp909XaxhPjWs6UX9qolISaslS3Gt0UgVr4lO7a5JUG2vkVGNrmVQTa+pTu2uLUghrUVHkauZSZWqvUfprUlGDazBPoWu8T3tsa03VbWpNC27QTwhtyk+ybrhQmG2RUmFtr1LRbtBQoG3lT95vBU7lbr1OK22ZTStvJUy2cKlOtXBfUR1wu1Elb8tTV2+jVL1xWFjKcCZalnFOW4xymFu6cwZccHJ7XONxFFzNcJVdpHD5XgVzQ11xdABdznIyXidzZl/cc7hhZHIQYetyVmNKcOVkIHEnZJZx02P9crlkynHuZUlwCmU8b8ZlhnF2ZpJyiGaCcoJnnHHOZ5xxdWhmcsdo4XHUaXZzB2p9cv5rrXIga/5yC2yjb11s6G/qbX9tam79",
    "20tEb9oxRaPXyEsv1spOp9YyUtDVWFQ90XNXic5JWB3Lc1chyvNXM8sIV6LKrFfAyQNXzcjtVzfJW1bVyK5VZciwU2HJu1FVyWRQrMn+T7bJkU88yhROocjUTc3JuU2DyWNM7so0TLjJnUvsyj9LLMrWSzDLMEqKy8FKcMsqSc7LrUk8yl9H/smOSBbKIUayyGFGYMevRvfH8Ueqxy5HKsZGRzzFpUZkxhVGWMaSRWfG0kP6xlpDacZ1QsvHVUK7x4lCHchrQmfJGUGFycVBaspVQhLKuUF6ydhD+8pbREbKT0O3yppDKMr3Q2XLTkMPy5xB4croQdTKr0FjyjRB/MmZQTbJfj/ax9ZAG8gOP8fHmD+2x/Q/Nsd+Pz7Hxj65xus+D8eyPSzHSDzix8g8lMcsPE/IzjtPyRM6bcmfOtHKGTqWyeY6IcqHOV3JhjhKyew3Ocp0NyrKkDa6ypY3FssuNz3LOjbQy8s21sv4NgjMrjWfzMc00cxGNJfM6DLVyzMyacqmM9HJuDQHyOsyyMhBMs/JPy+6ylUtxMrXLZLJzivKyhoqZsvVLDfLjCzay+UtOMsKL6TLkzBuzWwxTs1OMlzN2DLMzdMz4tAlM4fQuzVl0jI159QJM7TUdDFs1s8xQ9dHMV/XLTHl2RsyJ9qaLLHbpSz12+ctpt3jLlDcvzEq2xo5/9rMPprbHkMT25ZDZdtLRG8=",
    "fjBb7X6TXSp9glzDfIlc+nwEXBZ8CVsOerBaBXm0WHJ40VeteElX/nctV2F3RFaGdtZWoXYgVat1+lT5dlRUXnXrUzl1GlMndTVSknTUUft0NlIvc+hS1XP9UbVziFDqcu1RHHJ8UJJxkFBsca9Oc3FSTQxx8ksacq5KMnLHSJ1zh0gjdKpIg3QXS2l0jkw2dhJNY3W3Tj911E9Ad4pQgXYZUQB19lGNdkNRn3YTUVV2c1EpdtlRP3aWUYh3TVFOd/NQenaLTz12UUxJdK5LmHUKSjd14kmNd2NJYXe2Syh4ikyOeiVNu3sYTvF9HE8QfWZQMH3vT+R9p07tfPBOcXtlTrN6q02DeLdL13f4SQl2TkgUdh5FtHb9RPN4IETNeLdFS3l/RkB5gkcwesRHi3peSGV7L0mKfKhJn3wnSkR8a0qzfCpLDn0XSxJ9cUwjfHpMznxvTYF8/03PfVpNgX0BTTV9RUzsfkpMpX4ITBd+iUv1fdRLkX6WS4B+3EsCfyJLf3/8S22AFkw7gHxMb4AXTLyBm01ygXxN0IIKTYyCM05ygrlOhYJVUKqDt1HvguZR5ILIUjuDYFKggzxTRYIEU86CPFSDgHZTuYBmU2aAOlPxgIVUSX7LVHF9/lNffklTIH36UrN7YlP3evdU4nrgVmt7TFZYe2pWyHsRVsx6l1effA9W43vEV3J8SlfKfM1aYH1xWo5+MFvt",
    "fjBb7X9mXDt/1lzCgFpcc4EzXLCBcl0dgk5cg4NgXeyFM10FheBcNIZaXP6GWl4WhwxfJYfUXwOIxF+ViTRfFYnXX5mJP1/KiVNgFYpCYDmJKWDnh9dg1YfSYReIv2EJiRVhZYiiZDKI12P2iNVlZYeeY62I32Xkh1Fne4YRZ9aGAGjBho5oJIZoaNaG3Wijhu9o+IbraHiIYGcUh+xnuIiDaH+Ie2kIhpNpwIZJaUCG6WvuhlRspYb0bASG1mobh2hplIfNalOHwWwGiAdse4ncbVqJ8G4ph6Fwa4UYcUKFfXGQhR9xj4UYceuFv3KlhCpze4GGc1mBeXKpgg5xkoGvcI9/PG/jf0BwRH6Bb/V+K3B7fn9yuX3Jc9l9enP+fQlzYnuic+x7PnNXeolzWXrOcyZ6JnJLeiNxgXjkcYx4dnCLd+BwB3d2cCl3bW6mdoxusnXxbO51+2whdotsCXZFaid3UGqFdy9p3ngvaOB6tmg+etVny3u0Z+17wGdqfG9oHXxDaId8+mjhfe9np38nZ59/wWbOf+NlLYGvZIaBymN3gfdj+YPRY3WDm2LigwdjF4KeYs6EBWIKhC9hbYK3Yi6Cb2Hkg2Jg5oLnYF6CKmD+gVhgz4EYYBCAPWAkgBdfanzkXWB8oVzzfSZcyH6TXSp+MFvt",
    "ijRhQ4m6Yz+JoWDQigpg0onVYW+KEmEFijRhQw==",
    "ixJliImTZZqJkWNHibRk74rNZQmLEmWI",
    "ijFl9oncZo6JwWXjijFl9g==",
    "hw9ntYbcaC6GcmgJhw9ntQ==",
    "izNlyYuXZr2LD2hAiolnsoprZoeKn2Wuixxlzos/ZxiLM2XJ",
    "ia9mZomNZ+SJ3WjwiUlph4jJaSqIyGh8iCFnqYkCZkOJimX5ia9mZg==",
    "ixNoS4vuaZqKFmiJigNm+IpVZu2Kg2fLixNoSw==",
    "iHNpyYj+aj+Idmo0iHNpyQ==",
    "iYJsfoiDbBaICGuViCdrQomCbH4=",
    "jqJrWY11bDyKAGzviF1rX4gxaVqIv2pZiJxrAIkTajWIgGmfik5pQIy4agKOomtZ",
    "jOFs7YyzbUCMnWzTjOFs7Q==",
    "jIFtzosTbTCMgWy8jIFtzg==",
    "j5duMY8vbn2PZ22zj5duMQ==",
    "jtlueo5ubhuOvG5ujoxt047ubXiO2W56",
    "j6Fumo8YbwaQBG3Sj6Fumg==",
    "hxhxcIVScT6HsHCbhxhxcA==",
    "h8VxlIgOcEyIm2+miU1viooMbo6KQ21BjCpuMowdbyWJUnKEh8VxlA==",
    "i1Ry+4wicP+ML3JGi1Ry+w==",
    "i0hzCYqbc52KV3LAioZxtotccQuKq3IGi6lxRosDcsGLR3KNiwNzA4tHcqiLSHMJ",
    "iKJzMIipc/qICnPYiDpzPoiiczA=",
    "itdhXoxTYJmKg2IcitdhXg==",
    "ikdh7op3Yj2KBWJeikdh7g==",
    "icpiPYoaYzuJumM/icpiPQ==",
    "ib5jUYo7Y3yKDWSjioZjmorIZFSKpmOBizRj5YsCY4yLT2OMi0VljorNZQmJtGTvib5jUQ==",
    "izNlyYuJZhmL2mO4i75j84onYuWKB2JyithiOI16YA2M9GGrjT1jLIzWZBSNTmMvjQBhso13YF6O21/2j2BfFI+JWJWPwFhHj81Yr4/sVy6PpVT3jpxSqY0cUK2NhlDRjYlOr4x8S7CNQ0p6jiFJ9pC+SquSIExLk7JNP5TZTxqWDFSbleRX9Jb8WsKTY15xkpxhxpISYkmQ42JskY1ico/GZX+O1WjJjJppyovuaZqL1mkNi2NpKIsPaAyLl2a9izNlyQ==",
    "jLhqAo5jabyPmWobjqJrOIy4agI=",
    "k1VEl5TZROGVlkWylbBGRZSaRumVSUdslAhGkpNVRJc=",
    "kadEr5IsRQaS7Ua8krpHjJH8R2yRJUZHkP9FFJGnRK8=",
    "jOZHPozORmiNTEkBjOZHPg==",
    "j9hJSY3tSUCNLUX5jnpGL4/AR3+Qikk0j9hJSQ==",
    "jLJI9IwhSZeMHEk2jLJI9A==",
    "lxlJUpaPSduVqkjdllpHHZcZSVI=",
    "kvFJrpNpShmSpEnUkvFJrg==",
    "lSRIEJWbSh+Tp0eqk5xG1pQmR8KVJEgQ",
    "kDlJb5DfShmPrknCkDlJbw==",
    "lghJ5ZZHSiOV9UqslghJ5Q==",
    "k65KU5P3SzSTeUsMkzhKZpOuSlM=",
    "jDpJtYzeSViNgUndjEdLY4vxSxmMOkm1",
    "kalK6pLDTE2SHkwakVdK2JGpSuo=",
    "l/1MKphDTL6Xy03Ol4JMlZf9TCo=",
    "l4pOIZgETnCYIE8el4pOIQ==",
    "i8pMO4xHTJiM7k54jJ9RkYwQUXCLdFAljAdPsovKTDs=",
    "jBxRmo23UiSN3FOyjXdTu4wcUZo=",
    "mEtSUpi9VdWYGlPfmEtSUg==",
    "nKpVS5zfVdKcO1bknKpVSw==",
    "mXlV3JnoVkGZxlcFmXlV3A==",
    "l+VWrZfoVweXd1aTl+VWrQ==",
    "nQJVqJ0wVpecpFddnQJVqA==",
    "m+pXE5vAV7ibElefmyhWBpqjVBiYJ04YmLpNDJkeTSWb01IGnElVFJvqVxM=",
    "mQxVX5nJVz2ZlVfImMNWFpkMVV8=",
    "jv9YHo9SV5iPIFkijv9YHg==",
    "mAJYGJfKWa+W+VgzlzVXRJhCWCSYAlgY",
    "m95ZfpsrWqaarlpzmkFZg5rfWH+b51h8m95Zfg==",
    "jwFaJY96WVCPTFtQjwFaJQ==",
    "mlVcXZnOXAaZqFspmjRajJr9WuyaVVxd",
    "mDZb1JiwXHSYFFxcmDZb1A==",
    "jeNcTo3uXNCNT1zOjeNcTg==",
    "jlpcSI51XNeN6V0EjlpcSA==",
    "l7xea5aCX26XCF2CmI5dm5e8Xms=",
    "lmZfMJZ8X4iWEl+/ljNe35ZmXzA=",
    "jjxf040sX8OMtF8hjgldUY6OXZyN1l9ejlhe3Y5GX32OdV8Njr5fjI1IX6yOPF/T",
    "jBZfmoyVX26M2V+ujI5f0IzmX+SL7WAtjJNgTIxXYHiLqGCBjBZfmg==",
    "mZldopgaYBuWwWDclh9gkpYKYEKXXl71mTRdh5mZXaI=",
    "i6NgiIwtYI2K+WEzi6NgiA==",
    "kkVkYpHjZRaRvmRakkVkYg==",
    "kZ1msJC9Z5uQVWaJkVVkv5GeZj2RKWaokZ1msA==",
    "j/NoBI+oZ+6P3Wehj/NoBA==",
    "j5lpxI5WaayO8mlpj5lpxA==",
    "Z27BO2cjwO1l88FlZCnA42LXwTdiP8D8YS7B0WAxwYlgS8HNX9XB91/OwZRfycJfXsDB9F5EwqddtcJ8XeHCDF1qwgFdUsE/XQDBw1wxwgBcLcLiWxHDT1tow7RbEMQ2We/EFVkMwsJXwMHzV+7BcFdawDRWhMCLVr3ATlXXv2tWKr9HVZK/OlXevtZVEr44VYS9LlUfvZJS471yUxu98FIpvkVRkb3fUdq9NlFjvJZSDbuiUfS7KlFIuzxRFLrsUaG6h063uYFOf7niTT25r00tuRJNqLiWTPO4gU1ut7dM/bcvTUK29Uy0tWJNurVjTgS2SE6Rti5O9bbQT/i3NFBEtthRgbcQUVK2NVHjtbFRabVFUem1CVFitNxRY7RqUf60slLWtEBSorSmUza0PVMRtTRTVbVZU3G09VQEtTBTQLOpU7Sy2VRAszNUm7LJVHiyd1PEso5Tz7ITU3Sx+FP4sG9U1rChVOaxmFWOscZVn7FlVlWxIlXHsFRWJ6/yVpGwS1Z1r8JW5q8CWA6v/1fTsIpYm7D0Wh6wVFonr7Za96/AWuOu7VtQrjFd4K3lXrmuQV73rdxgFa2IYRmuGWH9rhhih63kYnCtS2LqrbZi265bY3mtvGPRrgpkU620ZTqt+2W9rpplqa/8ZNewlmOWsHhj+rDOY8exX2QUsddjZ7HhZBSzRWPKs9tkJrQfZE6zcmU9s81mCLMOZoCzH2das8FnBbRWZ/C0zGe6tYBoK7WJaH624WoRtrVqp7eIaOG4tGfwuwlo7bucaGS8nWiNvhJn9b7qZ27BOw==",
    "qBeYO6e/mGWobJnkqCGai6dZmrins5v/prOcBqbUnL2nrZzvptydLabdndqmeZ4Qpq6ehacBnnanFJ9vqCyfy6h8n4God6BLp2af+qcUoEenVqDYp+WgsafpoQ6o6KFPqPSihKg/otCnsqJ7pzihZadsoRKj3aG2owiitKF6odefk6HDn1ShRZ/JoJ2dz6Cem7Oed5yfnWCd8Jytnlubz53gmuubSJksmuuYjpsvlyWaa5aLmlCVeJmQlOKYapMGlrWTnpW1kv+TI5MKktuSfJMekKeRb45lkYGNWJIjjFaS/IyXk4OL9pPwjDeTfozlk6WN7ZRnjm+V3Y17lmWNsZc0jVuXvY3Dl8COsZhkjzmapo+DnDOQCJwVkFGcYpAKnZ+QW54sj2ud9o8UnmGPRJ5ujrSe0o7dnoeOap8UjjGe5I3hn0+ODp8ejb2fmY3Ln12NiZ+njTqgiI09oB6M5aB+jOGgYoxxoO+Ma6E5i12iW4t8pAqKi6RljBqiP4w2ol+OOaPtjqCkzY4OpUKPK6UfkESmLJH8pTeTr6UslGSl3ZT0pVqVf6cJlVOmj5Ysp16Xpqd8lxqn9ZdDqBeYOw==",
    "jLFxq4z0cmyMbHMejHVyFIw8cn6MOHJBjLFxqw==",
    "jC9yRovac4uLaXOIi1Ry+4wvckY=",
    "i0hzCYtbc4qL6HOyi7h0KIwYc+iLwXSqi150q4qbc52LSHMJ",
    "jD91CIw1dYaLnnTTjD91CA==",
    "jJN1loyRdRKL2HSqjC50F4v+c0+M/nKWjWZ0TIyTdZY=",
    "i811roubdSGMH3WIi811rg==",
    "i+l8yIuIfOeL/3xui+l8yA==",
    "jPJ8tozbfP2M2nyljC58vozLfBqMHnxhjWB7o4zGfGuM8ny2",
    "jTd9D4z8fNyNsHuKjTd9Dw==",
    "jhN+F42afmWN8X2ajhN+Fw==",
    "kA6EhY49hPWNIoRwi7GEpYwDhA6LwILrij6AkIqMf6KLsX9EjEN+Z4xCfrCNEH7bjeR+bY2nfyyOHX5zjsZ+cY99fc6P0H32j01+aI9+fviPU352j+F9/o9yfbqOn35rjil+V48tfAqO+3rdjhN6J44ed9aOlnY9jjR24Y5VddqOlnYfjlB1gY5ycKyPWXHjjuJyMo86coOPE3NGkEZzvJG9cuuSqnOfkpFz7JQgdFaUSHXlldt2rpZvd02WQnfNmAN4AJhtdz6agnb8mtx2TJyfdtmcQHhhnPx46ZzAeVGdbHo+nAh8tJt/fISah37imZ1+15mGgAGYRYDAl3KDCJbdgveWAYPblbmDZZUfg1yU2oKWlHOCwpQYgjuTToLVkr+BiJH1gfyR84F9kPSCSJDogwuQDoSF",
    "yQNXzch4V+7IyFiTyARYi8cwWdzH8Vp5x9tawcjkW0jIUlwkyIVc7sgSXmDHL2AFx2JgfcZGYWfGemICxatiPMUVYe/ExmKRxIliFcPRYdnDkGDwxGle1cP/XnbD8l24wpFdGMLmXV7CKF2RwnZeDsIdX57BBWHuwKxjtMEXZFfAaWTMwDxlk79RZUO+wWV0voBmQr7EZ5W/OmedvuZoIr21Z8q9uGiZvYtoS7z5aMa8xmiEvNxpF7v4aTW7OWhAuipqHbm7a+W4PGzduMpu8rgbcNe373CUt1hw1LbhcGa1sXBhtXVws7UUb8W0pW/JtHdu4bQKb5uzs2+Bs+Fv0LQ5b6qz7HAws1BwY7JbbzexdW+XsU1vA7DbbzmxTG6LsEFtcq4rbXSuUGx/rslsbK4+aoCtj2mOrhNnnq5jZ9+u+mYtsgtkDbL4Yv6zGGJGtTNgcrfvXUq5Clr7ukBWAboTVRW7flMOvNBUXLtvVR27SFXQvD9Wvr3sV0O/DFoXvrZak78GWu++O1s/vbdcer5rXIO+q1zhvnlcfL4hXKq9sFxWvm1bIb8PWwS+yVqNvyRaE8B6WsvCmlp3whxaR8EmWri/2lpjvv1Zgb6pV3m91lbevH1WnbttVZm7q1UevRdUgbwWUyi7+1JavSxOzL2RTsq9JU/IvW9QQ73pUBK90E+Cv5ZPH74sUHC/hFBIwBhRi8CqUNLA5VFPwaJQ5cJxUSHCzlCuwjtQuMIxUG3DNk/UwjBQSsIjULXCtlC+wnNRE8GSUNfA6FFDwNtQ1MCBUMvAHVFzv5hQPL6AUBS/kE99v5VO873ZT0e9ulAZvVhQE76QTBG+QEpVvwhIML+lR/m/Tkfvv8FHdsAORLDAYUTMwFlFbcGoRgHB/UWvwjdGe8S7RnjE5Ec/xYxHQcWoRp7GRkc8xy5HKsfxR6rHr0b3yGFGYMohRrLJjkgWyl9H/sutSTzLKknOy8FKcMswSorK1kswyj9LLMmdS+zKNEy4yWNM7sm5TYPI1E3NyhROocmRTzzJ/k+2yWRQrMm7UVXIsFNhyK5VZclbVtXI7Vc3yQNXzQ==",
    "vmFQH76RUHC+QlB4vmFQHw==",
    "q9FauqocWLargVjPq8ZZZKwWWSmsOVnBq9Faug==",
    "qYBe7am3X3mppl73qgpey6oiX5OpwV/SqfVgMKk+YEmpgF7t",
    "sPFZeLJ0WjayXlyGrtphd64pYf+tJ2HPrKxhhaynXqitTFzGrwRZ1rAcWVuw8Vl4",
    "qTpgUaoMYKepx2ENqhJhIaoOYampr2IbqWZhn6lMYhqoZ2HEqTpgUQ==",
    "qK5jm6tvYrqsR2TMq6FlkKsiZYCrA2YZqXhm0anfZi+pqGUCqK5jmw==",
    "Ts2M905fjn9NuI6qTleQCE03kBpNHpCXTHiQ4kqnj+dLFpEsSoGSA0nxkZlIOpHGR5GRF0cBj2ZF3Y9DRXyN5kWxjU5FSoyeRDmMbUJJi0VCKIrcQeGLDUEqin9AnoqwQECKQkBliaE/3YlQQEyJCUADiF1Ae4geQNWGvEG9hnFCVoVvQ1mFTkQGhAZEyIP7RNGEdEVVhAxFKYSzRcqFGkW1hLVGVIS4RdGDoEYigpxFeoJeRUSC0kTcgr5EiYF3RMuBQURQgNVE3IBqRLx/4EVsf/BFOn90RbKAJkY1f8RG44B5R19/6kekgItIXX/vSICAQEh3f+pJR4CdSViBK0rdgSNK0IGqS5WBakuLgiNL8YIgS/WCe0rugoVLaILIS16DUEv8hBtMDYVPS5GGP0wRhthNQoacTYSH/k6Hib9OZYxLTs2M9w==",
    "kiOMVpHQi1eRYIshj52L2I4zi6SNzImIjrOJhI87iE2OeYhMjnaHyJAJhw6Q9IVtkNGE65AOhIWQ6IMLkPSCSJG/gaKSA4GBkfWB/JK/gYiTToLVlDeCN5RzgsKVG4LDlR+DXJW5g2WWG4Palm6DOJdygwiYRYDAmYaAAZmdfteah37im398hJwIfLSdbHo+nMB5UZz8eOmcQHhhnJ922ZuJdqabr3XenMd10Z0odW+dqHXAne500J9adBShuHQvon90kaN9c6OkonPjpPJzi6V3c9ylc3OUpphzX6ccc6Sn9nMqqI5zOKksc9+qx3P+qc11SanUde2o4Xd2qLJ64KkBeySorHsqqFl8FaiefEyn+ny0qI184KhXfYynkn27p9F+mqhjfqqowH9ap55+/KfEf2WnWn/Jp79/7KctgACnDIF8poqB16bSghOmE4MCpf2Eb6V7hGOlc4TjpMOEzKT7hV6kF4WapJGGyqPYhqmjNIhnopiIiKJci22hOYtdoO+Ma6BijHGgfozhoB6M5aCIjT2fp406n12NiZ+ZjcufHo29n0+ODp7kjeGfFI4xnoeOap7Sjt2ebo60nmGPRJ32jxSeLI9rnZ+QW5xikAqcFZBRnDOQCJqmj4OYZI85l8COsZe9jcOXNI1blmWNsZXdjXuUZ45vk6WN7ZN1jS6T74x2k8+MDZNFjAeS/IyXkiOMVg==",
    "xahGnsWMR0HE5Ec/xLtGeMI3RnvB/UWvwahGAcBZRW2/wUMMva099r26PVe+uTxxvvQ8sb6TPfi/nT5yvp493b8YPFi+3zubvjI7Lr4uOky+wzs5vmg5lb3nOZm90DlJvws4db30OGG9fjfOvg83er2UN5G98jbpvx816L/6NdO/9jV/wOE2O7+KNsnA8jZdwOc2z8JoNxDC7Tszww063MFCPx/B3z1Pwzk71sOaOpzECTrOw7k7ecQYOt/DYDpawwI5bMNZN3DDqTa5xBs2m8OXNrfDYTdQwiI1C8IhNcXBUTUZw/4xisStL/7FMC5WxR4qXspwI8HMDx/Gz3waC9D7GQXQmxlEz44dnc8BHtbN8B/dzZsg/c0gJCjNqiWWzWcmPMxvJvDMDSfXyyQoBMsZKXXKLiloyc4rysrXLZLKVS3EyT8vushBMs/I6zLIybg0B8qmM9HLMzJpzPYy5sxGNJfMxzTRzJ01wMv4NgjLyzbWyzo20MsuNz3KljcWypA2usp0NyrKKDb5yYs3/MqHOV3J5johyhk6lsmfOtHJEzptyM47T8csPE/HyDyUx0g84seyPSzG6z4Px8Y+ucd+Pz7H9D82x5g/tsgOP8fH1kAbyX4/2smZQTbKNEH8yq9BY8roQdTLjUHQy1lC88r3Q2XKmkMoyltERsnnRCzKv0GqynFBlMpVQhLJxUFqyOVBm8hrQmfHiUIdx1VCu8Z1QsvGWkNpxtJD+saSRWfFqEae",
    "0BgU6s+eFKHQNxMq0BgU6g==",
    "vfk6nr4UO3m9Ujr9vXs54b35Op4=",
    "vj5HN71PRkq9GESzvYZDf70lQpu9P0FyvKZAK7zQP1O9ST9zvzJEyL8fRia+nkcjvj5HNw==",
    "evSZp3l7mWF5apkIeB+Z9HesmX12J5kqdfSZd3ZAmat11ZoTdZiZpHXmmTF1Xpj6dt6YhXbzmDB3ZJhUdqyXPXcqls54FpbGd6uWbXfNlY14G5Vyd9uUw3iKlOJ5aJRGexWRoHt4kdJ755E7fG6RP30jkgR+jJHJfsaSDn6bj659uo6Dfy2NPH3ujP99NY2lfIyNRntmjaV7UY5meuWOgXmrjUx5II3NeHuNxnhXjUl36I2sdzCNoHaji/N154t+dfeK6XV4ind1fYoVdvCJ2nbFiK13XIgZdwGHs3g9hzZ6Q4dbe1+FrXv/hcZ8HIb+fS6HWn1YiEx+2YoHfvCK2X+qisuAXoubgq2KKoOTiseEcYqrhf6JDoeOid2HoIo8hrSLRYbri8CJOI0AiFOOCIgIj36HlY/kiD6ROIeZkmGHVpJEh5yTHYckk6SHMJQshk6Ue4Slk6qEcZQwg+yUXILek7+CgJacgkuWT4GWlq+BqJZqgOqWWIDSltt/WZc3fvWYCn9YmOx+zJmlfoOZgX6NmLR9K5iNfK6Y5HwUmFt69Jmn",
    "P4zopz8f6O0+ueh2Ptzn2D4V50Q81ueVPSjnZTxj5zg8XuZlO8nmIzwJ5Jc7D+QtOuXjQjpt46c67uMyOqriyDnQ4qs56uIXOaLiHzoH4fw5++E4OWnhITkV4YU4w+DwOGDhcjeN4W43kODTNwXhVDak4Es2J+A2NlTfFjYD3mk2YdxxNuPb3Tcv3Dk3zNvfN5nbuTgF23U3qtsSOBrbFDgt2lI3zNpFN7/ZkTjQ2VQ43tf3OGvWujjq1s45YNYwOpfWOTp/1R07g9RRO+PUljwn00Q8vdPCPPDTbj5b0y4+29OUPr3TTz9g0tJAZdLLQE/SGUDa0jpA9tHqQmPR0ULP0i9Cs9LvRA3TI0P40oZE8NK+RSzTJES301FE0NP0RaLTiEa609hG2dJ4R3jSkEfZ0VNHWdDJR6fQRkd7z7JGzM9xR+jO8UfhzZ9JAc0rSOvMzEmjzCFJvMyUSnjMm0rPy55LTsvNS17LSkvAyyhNjctcTfvK9k55yz9ObsndTtvJyU80ykBQdcmZUODJ8lHoyM5SucjbUu3JSlOayQtTjMleVATJbFTyyJJVqMjRVh7IVVaXyKZXu8glWNXIJVjEyGpZ0MgZWf3IYFlXyXVYH8qMWM7KzlicyyVZKcszWCjLjFhozAhYE8u7V2rL31e2zHVWxcxjV77NLFc9zS1XWc2pVu7NY1buzadWUc2lVpvOH1YFzs1Vec6BVNbPPFSPzwdTgc+BVAfPiVPt0FtSodEfUzfRTlLg0WVS8tG4Up/RblI20fBSfdIzUi/S7lKc0zNSN9NmUnTTe1I41EhRxtS4Ui7VpVCB1mNP39Y2T5/XAE7A1vFNydh+TjHYy04L2R1NM9kcTUHZmUy82hZLvtoxS3XbmkwF2+5Kk9yJSmncOkrW3CNKINwhSdLdhEiG3b5IC98UR2TfLEdl4MJGX+KVRl/jbEV64+1Eu+QWRI/jxkQl5A5Ea+RqRErllUPG5wtCqea3QmTnFUE45vs/jOin",
    "dX2KFXExi5lv6Y1dbxqNIm8wjKtt3Y18bQqNFWz6i/VrsIvIa6WLUmr5i09qu4vAak6Lj2qoit9qlIl2a5uIoWsViBBqgogJafCImGnxiEloSogkaDiJAmfHiRpnYYhdZrqIPWXCiIdleYkMZS6IemQhiNtkLIiFY42IYWNOh9BjwoeUY3iHJ2J0iDZh/IhXYY2H52GjhxJjH4Y5YauFlmFBhM9ha4PnYfSD9mIMhSxirYVTZHyEvWXMg79l1YG4ZkCAZGWKgBhl4H+6ZbF+nWZufV1nVnzxZmJ9TWZufNZoQ3wnZwB7gGbceotnMnpdaFB60mkAeYBreXwJapd9J2svfJprdX0Na/58mG5qft5u9H46b9R+hXAkfdVxd36mcfB+PXGAfYdyFX1ScnR91XOmfiJzuX58cx5+oHNkf1x0334Bde59/HVWfR9153x/dnp9knaFfpZ31H00eNB9e3jEfgl5L35NeHh+7HklgDR47ID6eY2BWHjTgWF5hYIkeXGDAXq2g9p7VoN/e6SEanxMhLx6Q4dbeD2HNncBh7N3XIgZdsWIrXbwidp1fYoV",
    "rm9rW63KanytGmrxrI1p+K25aN2tj2mOrm9rWw==",
    "sshv7rIEcHKyAXEnsXFxRbGpcgqxR3IKsb9yybD4csiw8nTesIV097CndVmwOHVbsHh2MK/ndmKwYXbzr7t22rAQd1CvbXdyr7Z3/q91eDmwC3hRr+d4yq8xeKOuo3j2rxh5Cq8seXWu0Xnlrip5nq3ZedyunnouriJ65a3Fes+t/Xt1rJd7RKyke/asOHxtrFB7RqvHe6WsN3r2q5V65KvoejyrWHotq5F54qsfeW6rZXloqxd4fqwCdbur4nUOrI50hqxMc96sjXPSq7ZzeqrHc/6ppHP1qHBzLqccc6SmXnNqpjxy06aZciOmHG+9podvK6ZpbcOl9m2YpfFtJqafbKenC21ap/ZtJKhKbZSo0m13qZNt5aoFbTSprG0/qbZspKkVbKmppmx+qWlr8aoAbA6qAmuJqX9r0qk9aV6ptWkLqp9piqr4aOWs0WfOrQ9opqykaPqsy2lZrBVpzKz7awOtzmqPrm1rna7JbGyuUGx/rittdLBBbXKxTG6LsNtvObFNbwOxdW+XsltvN7LIb+4=",
    "qS9qJ6hqahmpEWlfqS9qJw==",
    "qThqR6ljawuozmr/qQFrYqhwaz+pOGpH",
    "Z27BO2e/wVxno8J0ZxLC7WeCw41nl8UJaYTIemthyKRrq8phalLNU2tWzolq5s72aYDOpWlxz71o8s+babzRqGjS0ZpoTNJ/aWfSymi+05VpYdRBaDPUVmYv1aRlEdUlZEHWPmMT1nli79beY4nXKmOR19xjD9jCYoPXvmGL17ZhxddLYXHXa2E01tdhltZJYW3V6mCG1stfbNY8XxfWiF5B1mNd7tTlXkXU3l3a1EdeeNQOXzvUcV9w1ARfFNO9X7nToF9O02lfZdJ7XljRfF250Y5datCqXPvQvVzoz2pbiM29W6fMNlsGy/tbRMuuW4/L5luEy0tYnMslWM7KzlgfyoxZV8l1Wf3IYFnQyBlYxMhqWNXIJVe7yCVWl8imVbrH4VVPxp1Wl8XWVtnFb1aZxRJXKcUMV/TDNVkRwtRZvsP6WxDENltow7RbEcNPXC3C4lwxwgBdAMHDXVLBP11qwgFd4cIMXbXCfF5EwqdewMH0X8nCX1/OwZRf1cH3YEvBzWAxwYlhLsHRYj/A/GLXwTdkKcDjZfPBZWcjwO1nbsE7",
    "h5mSYYjPksuI7ZN0iYKThIlik/eJuZRNitaT5Yt7lD6LFJTfjFaVAI0tlYmNVZccjiSYfY7kmN+OAZscji2cfY7Wm/OQppyCkFuc5Y+bnNuQWZ3Qj/KeNY//n7+PbaBYj96h4416otaLkaH5iYujlYnapDGIPKSehn6lq4XYpUGF6aR2hOijY4QCo7GDWaNSgzmkEYHmpAiAiaMygPCi3oCEoS1/lqC/fgSesX2snVx+MJx8fQmcAnv2nJB8GptEexCaYnrvmVZ8FJhbfK6Y5H0rmI1+jZi0foOZgX7MmaV/WJjsfvWYCn9ZlzeA0pbbgOqWWIGolmqBlpavgkuWT4KAlpyC3pO/g+yUXIRxlDCEpZOqhk6Ue4cSlEyHnJMdh1aSRIeZkmE=",
    "cv5rrXLNbAJztWuJdehsPnaMbrJ3bW6md3ZwKXfgcAd4dnCLeORxjHojcYF6JnJLes5zJnpjczl6HnJaeaxym3mAc+B6VHQLeWx0SXl9dUx51HWLeXN13nhMdbR4WHY0dth1aHbpdgV1uXZUdah2tHTodm90knWZcrF15XL0d1xz4ne2dJd5znUNecB2Gnqsdml7m3YEfAd2K3x+dVZ9H3Xuffx0334Bc09/XHMefqBzuX58c6Z+InJ0fdVyFX1ScYB9h3Hwfj1xd36mcCR91W/UfoVu9H46bmp+3mv+fJhrdX0Nay98mmqXfSdreXwJaNp5YWimeHFpVneeasd4kWwAeE9qu3faavp2WGm7dblo7nZ4aGZ2F2kadSNq3HQmapZzcmtMcy5r5nGVbUNxIG0XcHttoG+wbWpu/W/qbX9vXWzocgtso3Iga/5y/mut",
    "qBeYO6sTl2Oq1Jh0q72aSqr7m3iq4ZyPrPmclq2OnCWuu5xTsYybP7Kwm3mzJJsws6CbprN5nB+0IJvutSucX7UInb61gZ54tXSfJLQxoh+0PKODtOukgLTopW20qKaPs9CmgrPAqJO0f6imtGOpg7P6qZq0NqvytH+sj7USrKa1Ea2YtdGtr7VMrhW1Z652tKKu7bTZr0q0A687tISv27Tsr1W0+6+ZthavfLZUsA+2EbDLtOyw+bV4sW61Q7IDte6y4bTvspm0v7H6tD2yubNWshWy57K2snSyTLLEsY2yILJOsguyDrG8smSxO7GqsPiyL68qso6ubLIHrb2yU62CscitXrJ8rN+yg60Asv6r47KLqxmzgaoEs0qqTrLhqfKya6misqeoeLGZqCux6KhJsTinua+spvCvtqbnsAGmm679pWSukqR9rLGjZautotir5aIcqxyjyqslo3GqwqOzqomkQasgpM6q4qSpqzulFqsxpbWpCaS7qT2kmqgSpYeoPKY+pymkj6Z4pWqlVqVupLCjjqTuouSkpaJyo2Oj7aOvowiitKMuomGj3aG2pq6hEadsoRKnVaHpqAmiwKjKoqypGaIXqOihT6fpoQ6n5aCxp1ag2KcUoEenZp/6qHegS6h8n4GoLJ/LpxSfb6cBnnamrp6FpnmeEKbdndqm3J0tp62c76bUnL2ms5wGp7Ob/6dZmrioIZqLqGyZ5Ke/mGWoF5g7",
    "ahG2tWrVthNrFraabJi2PGx7tV9tBbUQbEy0oGxZtFRtFbPRbP2zKG1YsuhsubJ8bMqwymwJsLFsArBSbQOujm3TrntuFq7WbcSvJG55r0NuR6+YbsCv5W5vsB5u0LAcbwKwtm91sJBvCLGFcBCxsm/usi9wbbLecPCyr3FCsvdwgLQDcIS1UHGStQlx87V+clu1a3IgteVyrrXscuW1Y3OMtWtzhrTpdHW0qXX8tdN2craydxi2lHirtzR5Nrbpefm3NHqntsx6x7cue1y3SnvQuKl8lrizfDq5Jnx0ubl9ArnofE+6In0Ruq17ZLs5ezm7sXpfu3V5b7vVdne74HatvDx2SbvYdQy8ZXR2vClzJ7yncsG903FvvcRxdb7YcP6++HD8wCRwfsAvcJPAxnF5wLpyRMHccbnCOnHawuRxFMPVcVTFv3Gwxh1wr8a3cXnJvHKByZdyhcqUcyrK4XMQyz5xo8tycF3Kjm6cyvVu/suubjbNTG5gz6BsFdBPbETPoWzBz4psm86Qa1/ON2pSzVNrq8pha2HIpGmEyHpnl8UJZ4LDjWcSwu1no8J0Z3/A4Gf1vupojb4SaGS8nWjtu5xn8LsJaOG4tGqnt4hqEba1",
    "WDV/wVgKfrdXUX66V5x+IVZ2fbJWVX4DVfZ8slPYfH1TxXwRUqx8MFI3fO5RL31iT/p8v1CpfX9QMH5sUOB/ElCvf2lPrX9cT7x/0U9Zf+lOn3+hT29++E5/fpFNVH6zTJV+JEzDfJRKNHwpSt57xkpwe3NKtXsJSdl62EnYek9KpXpySsx5nEtAecxME3laTPp5+01CeapNK3oOTVR5tE13efNN+HmpTVV5lk2leTRNXHhrTSl4zUyieNRMdHhmS754MUtOd6hLbHbhSwh24UrrdlRI/HU8STp0y0iydE5JmXLeSSJx+UlycZ1IEnGxSOBxTEkXcHNIinAQSJ1vFkn9b21J2m5ySo5uIErybldK7G3kS1puJ0vbbd1MIG4/TGJt5k0sbj1N0G4BTb1vKE67by5PeG6PT8lvA1ASbo9RL27lUhZuQ1JUbpRSEG7gUpNvG1J8bqxTBm53U6htUFOAbQFStW2HUnFtIFMobDxTBmsZU3xqi1PlauBUT2p5VE5p8lOzabFT6GlJVIBpj1TZakJV/2n0VzRqclgZa1hYi2sVWI1rfFlDa2dZZmvmWjhrhFmzayRa+WrzWrdqjlu4aqtcFmvtW5hsH1wIbMdbcm4rXFRuUFyvbrxdlW6vXf9vmF7Pb8xfRHGWYBpxlWD7b29iMW5zZBxwI2QFcKZjcXBiYxtwq2LPcYxiCXHnYbRyk2Bjco9f4HNkX3hza193c+Ff1XPxX1V0J19ndcJeZnSHXbh0k12+dEhdKXSiXVh1cVzmdpRdd3bvXoF2xF4Yd0ZeqXh1XnJ6QV8QemZewHtjXLh8mFyFfRZbjHxfW0d9I1q3fPtak33wWil9tlkrfpJY33+rWDV/wQ==",
    "fKFc831EXb6AF19qgD1gJIEYYBCBWGDPgipg/oLnYF6DYmDmgm9h5IK3Yi6D02FihDlhhoQFYgqCnmLOgwdjF4ObYuKDtGOfgfdj+YHKY3eBr2SGf+NlLX/BZs5/J2effe9np32zaE58smjxfBZn03yFZzN7XWZUepZkiHj8Y9R5fWIKeTBhg3hEYS53s2F1d19g3nfBX9B3pV3zeAheNHhHXUR5IV28eaFdgHnBXd56bF09efdcdnlRXEN5H1uXeDRbZ3esXGR3iFuIdkFbkna0We92FFmhde5YvnaBWGd2mFjgd19YKHctV2F4SVf+eNFXrXqwWgV8CVsOfARcFnyhXPM=",
    "RPB/wES1f1tERH9wRDR+6kOqfw5D736xQ7B+F0RafdZEKn1HQ2J9tUN1fP5DKHzrQqh9KUK+fYBCQn0WQlB8rkNce+dDJHs9RIN6q0UfetpFUHoORfd5z0bCefFGvntKR2p63EdCempHwHrOSBB6S0k6em9Jr3odSdl62Eq5exVKcHtzStR74ko0fClMw3yUTJV+JE1UfrNOf36RT29++E6ff6FPEH/hUOB/ElAwfmxQqX1/T/p8v1EvfWJTOHv8U8V8EVPYfH1V9nyyVlV+A1Z2fbJXnH4hV1F+ulgKfrdYNX/BV6iABFe8gJ1YuIICWCGCeVksgmRZ9oMOWh6EH1nFhLhaNIUTWg6GYluah+Jb/oo+XNeLM1vDi39buIv0WrGMvFpGjddYh45NV+2PHVaUjvdV0o5YVSeOlFRUjgRUTY1/UyCNeVLBjGJSrI31UfmNpFFcjuRQz47SUOCPXlB9j2BQJo7mURSNq1B3jV1P+I23T5aNhlAojTFPloxSToyM5k5DiNhNhIf+TUKGnEwRhthLkYY/TA2FT0v8hBtLXoNQS2iCyErugoVL9YJ7S/GCIEuLgiNLlYFqStCBqkrdgSNJWIErSUeAnUh3f+pIgIBASF1/70ekgItHX3/qRuOAeUY1f8RFsoAmRTp/dEVsf/BE8H/A",
    "WRHC1Ff0wzVXKcUMVpnFElbZxW9Wl8XWVU/GnVYeyFVVqMjRVPLIklQEyWxTjMleU5rJC1LtyUpSucjbUejIzlDgyfJQdcmZTzTKQE5sybVNnMoiTGrJYEw8yHtMoceUS6THokwcxkxLTcZKSvzFH0tYxONLC8SPS8vD3ktvwjlL9sGnS9DBB0xlwIlMT8GUTsXBQU5/wNNO28BuTn3APE7SwBxOfb+5Tpm+t04gvldOHrvhTmu7eE3BuqhNvLnqTn+54k63uYFRobqHURS67FFIuzxR9LsqUg27olFjvJZR2r02UZG931IpvkVTG73wUuO9clUfvZJVhL0uVRK+OFXevtZVkr86Viq/R1XXv2tWvcBOVoTAi1dawDRX7sFwV8DB81kRwtQ=",
    "wHxlH8HZZTbCAmZCw15mnMJgaPDCj2rPw1drH8QNbMDFam0nxg1ur8fvb6rGHXQfymN1RMiLeUvIM32+xTR/kciqghjH1IcAxjKKlMUciozDpIs1wnWN7cGhjfbBSY0rwaWMZMC7jATBhIkawe2GMsGahdLCLoTrwhuD5cGuhAXA1oOBwROCSL9kgn+93YEdvUKBGLx6fw26G31euf18HLqae866kXrKuyZ6JbsQeUW75He8vAZ1KrzldOy8E3RvvDd0Ibu8c8C6gXQBur1ybLpFcuO6Z3KUuA9wwLjKbvK4PGzdubtr5boqah27OWhAu/hpNbzcaRe8xmiEvPloxr2LaEu9uGiZvbVnyr7maCK/OmedvsRnlb6AZkK+wWV0v1FlQ8A8ZZPAfGUf",
    "a2Rv32rlcDxpDXBfaIpwA2eWcKNng3ANZqxvxmZ7cCBmAW+LZPhwaGUNcLZkRHDzY9pv02KLbw9iMW5zYPtvb2AacZVfRHGWXs9vzF3/b5hdlW6vXK9uvFxUblBbcm4rXAhsx1uYbB9cFmvtW+dq0lq3ao5a+WrzWbNrJFo4a4RZZmvmWUNrZ1iNa3xYi2sVWBlrWFfKawdYJGqxV9Bp6lh6afxYtGkaWctpAFpCZ4ZbFWawWv9mMFoRZhlaN2VeWd5k5li3ZYBYR2Y/WF9kWFnpY35Y7GLiWXJihVhvYuRYRGPuV+1j41egYyJYSGJ9V6BiEFhbYdZYeWF3WDxglVeUYGVXRl/JWB5dl1lDXN1YOFx0WDlb41eNW01YFVnaV4JY1lhvWPxYyle9V+5XeljlVlJZGFV6WmhVTVmIVD5aSlNEWfRSrlsEUg5bF1KuWzRR/VrNUadbTFE6W29QNVsET4hbPE84W91PjFvUTthc904lXQxO7F30T09c1k+dXSBQW1yIUJBdElFJXBpRUFwxUaxcKVFXXRxRUFyXUI9dMVBdXO5Pn14AT3Nd/lAqXuJQuV4qUdpdRlH6XGVSnF1QUgFd1lJiXXBS1F3cUxpdjVMKXVdTrV2bUwteJFLQXn9TE14ZU6ZeOFRQXSxUuVzoVEZcjFS3W6VUg1yWVMBc5lRSXSBUyF5NVFhewlT1XYxU+V1eVZVdhlUGXfVU4l7OVUBdGVXOXNdWg1xCVsdc61aOXSZV016AVZJd+1YqXmJWxV2cV0JdwVfNXQ1X6l0SWMNcSFjQXGNZkFxfWNpdI1jOXSFX613GV+Vds1dHXpBW4l6jV+ZdSlnLXchZk16hWA5fRFlLXrVaS1+lWhdfkljVXxBYK2CgViVg5laYX/NXcmEdV3lhOVivYGlYv2C9WSpgU1lIYD9Z02CpWfdgN1oNYMpaAGBMWdBgXVlNYMhZKmBxWMthQ1i3YSdXi2GMV6xhB1dfYCRXm2AcV0Ng+laeYLtV6mFeVKBhflV8YRpWE2JMVgZhuFXIYSFWCWGJVPRgt1NLYldOLWNdTg5jLlAmYzFPGWOhTpdjaU30YrNN9WMBTK9iDkreYuhKA2TvTxhjSFIhYp5R9WMIU65ivVHtZIJTxWO8VHtjsFYGYrhXImIfVwliPFdoYwJXnmHOWMJjC1e0YiRXKmLEVzBjw1YaY9lUbGS2U55lC1O5ZNtVI2YhVtpmhleoZlRYZ2awWINmhFntZWpbq2RkX7Zi7GIDY7RjQWPdZLhkv2RVZGJlN2WrZaVk/WY/ZYBmb2YAaHRmx2gFZ0podWdoZ6Fnrme2aCNpbWiRaVVohmn2aehqdmoqa1xpSWxgagxsgmnrbQ5qk202ak5tfWsUbhxqf24Qa3dvKWtkb98=",
    "W2k+W1vBPqhbSD83Wwg+jltpPls=",
    "XSJFQVu9QqBcOECnXPNBBV2LQldc90DyXDFAhl2rP1deyD/oXgFAq17JQDpfPUB0YJhB/2CdQrZgPUMeXy9Ctl72QxleWUMNXvlDKF8pQsBgO0MkX6REQ13+REhdY0TdXZdFTl0iRUE=",
    "Wz5B/1tNQxNcWEWsWkZEd1s+Qf8=",
    "XeRHKV4OR3tdBkcwXQxFfl2jRUpdbkTVXeREXl6rREdeikTbX7VFTl6KRfNd5Ecp",
    "XlpJrV3KSXhd1UjTXQBI0FzCSGJdoUgQXVRHkV4UR4hd4kbvXoZGEF/CRVJemkTXXp5EZF/0RHRgZUSnYIlGaF+NRp9f+UemXvZIIF5pSQtetUmeXlpJrQ==",
    "YTpKJGCITAdfZ0yoXvFL5l9ESdVem0kOYCBH01/aRqlh1EbmYfxHcmDCR6dgl0g0X+xIQWBCSORgcEi0X/lIQmCjSDpgvEfFYPRIlmERR+1gxEexYfNHqGHkSL5gTkoUYbxI/mE6SiQ=",
    "XV5MZVzWTLNb8Ut6XEpIpV0vRzldrEfhXLBIf13XSRRdJ0pyXbdJiV5XSfdeIEpYXoJK4F4TStdecEr3XjdJxl8ISche0UtBXdJMWV1eTGU=",
    "YX5LZWJSTI9iQk1XYNNML2F+S2U=",
    "YJpMIGIpTV5hPE3CX3pMuWCaTCA=",
    "WiFOZ1j1TqNYYU28Wc9OEVoeTTpbe0x8Wo5OVVohTmc=",
    "YepN02F9T1Jg/E/aYKBPvWCOTvthFU4DYepN0w==",
    "X29Qd15sUG1eElAOXhNPM10bTsJdbk2EXNxMzV4YTDde00tZXtZMTV+mTSZeRE6LXuxPp16yTs5eUk6yXn1OL188TeNfuE0uYRZNu2ANTu5gNE/PX29Qdw==",
    "WyZPFFrWT2pbTVAjWyhRCVrAUW1ZblAZWP5OzVqPTnVblUy8WyNMWloETQlZb0yfWtJJ8FuuSSJbg0tzXSZNv1u+TqNbxU9iWyZPFA==",
    "X/9S92ADU9peeFNEXitSyV2JUtVd+1JvXYZSFl49Ue9fC1C4YC5QAl8XUWBgDlBFYIhQh1//Uvc=",
    "X/5UC2DVVN1fqFbXXqNXwl7AVv9eIVYbXxNVGl5UU4Zf/lQL",
    "owiitKPto6+icqNjouSkpaOOpO6lbqSwpWqlVqSPpnimPqcppYeoPKSaqBKku6k9pbWpCaUWqzGkqas7pM6q4qRBqyCjs6qJo3GqwqPKqyWiHKscotir5aNlq62kfayxpWSukqRMruKkV687o++vWKQ7r46kELAmoz2wbqM3sPej3bDRo8GxSKMVsXeiprEKoVOxbaFJsCygV7AYoFavxZ8csIadvrA2nd2wvJ1ssPSc96/nm1mvw5rNsDuZ26/amWuwZ5j7sFGYoK+Slqmvw5X+rv+VOK9QlDasMJLHrF+SnawAkjSsQZFjqr6QqayRj9ar94+uqpaOEKrrjMur14uaqy2MIqnZjfCpV45sqJ2OJ6cVjVOlmI44pFGOjaJskNehmJHToamSjqIsk6Oh45QvoOST5Z/jlLifsJVsnnuWMp3qlzad0JY8nLSX/5wcmNabRZoUm6Oa/5qxmsKZqZu0mYqd4Jrrnlubz53wnK2cBJ3hm6ueTpvWnq2dz6Cen8mgnZ9UoUWfk6HDoXqh16MIorQ=",
    "azTOBGybzpBswc+KbETPoWwV0E9uYM+gb2vRoG9M0qVvutOhb2DUc2/z1L9wmNeFcCbZSm8y2pVvWdtDbr7bX25x2+xu/d0PbmvfCG4K3zhuwOBAbqXha3DG5FVuXeRYbpbkuG9N5Hxu3eU5cC7ldnAj5b9vVuYWbsbm927H5cluKuX9biDne2226CptAucrbXLoDGxY5/Fs5uhWbMzosm1T6M1s/+lrbSzp4myk6bxst+qda6vqu2wQ65RrVOyeakTslGoJ7RFphexnaHfs/mmM7UVobu6CaSLuvmit7tVopu86aQ7vHmij78doXu8QZuLvd2bR7sBng+3nZzjttma97h9mpe2pZ7rtj2d87OVm0e0wZwLtdWZ/7Shmfu14Zefth2YA7Q9mVe0KZffse2U37J1lxesMZgvrd2Zc6yZml+t9Zr/rGWYd6qVle+rjZW/qTGXj6e1mPOosZhvqhWa96qVnGeoGZuTpmWeE6P1mUeiPZcLo8WYU6JBlQug5ZXnn82UM5/hku+eAZPvliGSj5cRksuVGZFjlN2RA5bRj6OUfY0HlSGMH5gpjiuZ/Ymjm0WFQ5rVgleWKYPTk+mGy5U5hhuSwYhzkSWJX4z9iz+MpY3fiHmRt4eJjyOGtY7PhEGLT4ThjDd+XYs7fNWJQ33NiZt7fYVvfA2De4ANfxt9XYH/fY2AS3yJgA94EYHbd2mDo3NNhrNyLYZfb7mES29VhWNtGYfvbbWJA2wViY9iSYtzY/mOR19xjidcqYu/W3mMT1nlkQdY+ZRHVJWYv1aRoM9RWaWHUQWi+05VpZ9LKaEzSf2jS0ZppvNGoaPLPm2lxz71pgM6lawXO8Ws0zgQ=",
    "YlbngWIR52liNeblYlbngQ==",
    "ZC/o12Os6O9j8OhtZHTohWSA6O5kL+jX",
    "YbrpM2Id6LliOOkIYbrpMw==",
    "Zl7pI2Y76ZhmA+lMZl7pIw==",
    "Zbft/WUs7d1lHu1XZdntVGWK7YRlt+39",
    "ZmvuTGXr7e5mS+2+ZmvuTA==",
    "Ts2M90+WjFJQKI0xT5aNhk/4jbdQd41dURSNq1AmjuZQqY9sUM+O0lFcjuRR+Y2kUqyN9VLBjGJTII15VE2Nf1RUjgRVJ46UVdKOWFaUjvdX7Y8dWIeOTVnGjghado6AWr+POFpAj01aR4+aWwaPsVtFkadb2ZIjXDiTxFuvlARaVJNvWQKUrFi2k4VYb5ObWGGU0VdXljxXYpdJVpWXO1aTl+VVEZfaVSaW6VTElm5R+pbHUeCXSFCUl9pPKZvtTmOc9UvFnYFLA5z4SxudYkqhnUBKrZzCSTOcOEl7nNhIvZyHSAWdQ0b9nRNF0Z2KQ7af60Ojnw1EOJ4YQiKcsUJqnAhDfZxJQ1SbB0PemsRDdJprRA6ZpkOImDdEpJibRRqXukP0l75DwZbmROKXJUV6llFFr5coRleXakaxlwtG3pWOR9aV8UjUlVFJOZQkR8iTq0hgk0lJnZN2SNWSoUiekc9J8ZGZSoGSA0sWkSxKp4/nTHiQ4k0ekJdNN5AaTleQCE24jqpOX45/Ts2M9w==",
    "j+5tgI/obTCQbm1dj+5tgA==",
    "mZldoptVXpyaV1+ZmBpgG5mZXaI=",
    "jnJwrI9Sb+aRgWyKkV9tCJGrbKmR8W0AkUFt/pErbvOTt2rak9toQ5ZDZIKX/GQCnO5gapy2Ye2bzGMxnOtkvpyjZcSbgGYqm4VnrJf0aeaZY2oDmh5q8ZoFa+aagmvJm5ZsZJuGbRCb6W1/m4VuApw/b06cNHBmm7hwMJtXcKma7HB6mhNxNZmmcMOZJ3HUmEJxvZfSckiYP3LQmRRy65hOdBOZF3PXmMp0Zpl8dG2ZjHTTmh10opn3dT+awnZmmoJ2/JjRdw6Y4XdkmG13PpgDeACWQnfNlm93TZXbdq6USHXllCB0VpKRc+ySqnOfkb1y65BGc7yPE3NGjzpyg47icjKPWXHjjnJwrA==",
    "k0hp1pNqap6SkGq7k0hp1g==",
    "krVsMpI3bC+SEWurkoNq1JOFapeStWwy",
    "knZsSpIVbN2R9GvuknZsSg==",
    "YOzmX17S5vxfE+epXq7oTl1k515ddObAW73m4Vnc6HFY5ehkWRrpCVgQ6PpYjOoVV/TqC1cW61BVqetPVDHr41Pt7KZUROzZU2HtjVPy7q9Tke/FUs7wV1ME8MRSCfFkUjfyz1Lj8bRTcvL6Uofy6VHn81VRZfMPUhXznlH39H5RPfSlUZT0wlHd9cNRP/XEUYn2Ak9v9etPTPZfTuL2Qk759qZOaPaYTlv2703h9v9N5PaZTV/3Fk149+pMZvhzTMT4IEwF9/hL9/cZSz33WkuI9yJLHvcCS3D2p0tB9l1KX/ZpSuz2IUqS9VFLDfU1Sqn1B0rx9IhMgPSaTAXz6EyG8+RMPfPbTGfzXUyd9DxNpfQITYjzhE4p81tNy/MQTe3ytU2K8uZNdfKWTYnyNk4H8i1N9fHPTmPyXE7I8cdO8/KMTuXxy0+38aNPrvFGUAHxZ0/w8gVQavHtUI/wYVAn8HlQGu/qTzPwJU7M78RPie8UTuHt8U+U7UhQ+e0hUfTsL1IY6yxRp+r5UZrqXVIC6XJRqOjPUcfnyVKC5jhUPOSoVfbkWFdM4r9YceIwWQniblmC4ixaD+FEWzTgoFuz33tcmt9XXTHelV/o3gdgEt8iYI/fKWA0341fxt9XX+TfomD83/xhW98DYmbe32JQ33Nizt81Yw3fl2LT4Thjs+EQY8jhrWRt4eJjd+IeYs/jKWJX4z9iHORJYYbksGGy5U5g9OT6YJXlimDs5l8=",
    "XdbqH12V6blelOmgXdbqHw==",
    "Xqjqnl5Q6lpezepRXqjqng==",
    "Tp3w2k4V8FpOWfA7Tp3w2g==",
    "U6zw/1NV8LRTsu/qVDzvw1Re8ERUSu+kVM3v21TU8MFUHPDcVADwOVOZ8HBT4/C3U6zw/w==",
    "TzXxJU9o8HtPkPDLTzXxJQ==",
    "S07zk0rt8zFLa/J6Szbx9ExZ8TNNZ/GHTXzyLEyY8f5Mt/JZTE7yVEwi8ulLsPKyS9nzZUtO85M=",
    "gtBzf4JSdACC6nTrgrd16oMJdrWBRHZzgTh274CcdvaARnj8fth5vX73enZ+onpOfoh7MX4Ve5J+uH2ofhd+R37kfu5+R39sfsaACH+FgBl98IDHfc2BWn7Egfx/yIH1gC6CuXxMhLx7pIRqe1aDf3q2g9p5cYMBeYWCJHjTgWF5jYFYeOyA+nklgDR4eH7seS9+TXjEfgl40H17d9R9NHbBfoN2Z353dhp6rHUNecB0l3nOc+J3tnL0d1xysXXldJJ1mXTodm91qHa0dbl2VHbpdgV22HVoeFh2NHhMdbR5c3XeedR1i3l9dUx5bHRJelR0C3mAc+B553JXemNzOXs+c1d7onPsfQlzYn2KdAN+b3MHfitwe36Bb/V+2nBKf0BwRH88b+OBr3CPgg5xkoF5cqmBhnNZgtBzfw==",
    "YY2H52CCiJtg4onLX02KS19LiwReOIvnXHGLOVzXizNb/oo+W5qH4loOhmJaNIUTWcWEuFoehB9Z9oMOWSyCZFgogoNYIII5WLiCAlgXgXtYUYFDV+KBDFeogARY33+rWSt+klopfbZak33wWrd8+1tHfSNbjHxfXIV9Fly4fJhewHtjX+d7VGA9fGBg43xpYNZ8+mKdfCZi/n0gY9h9VWQBfcxlvn3SZkF9LGdWfPFmbn1dZbF+nWXgf7plioAYZkCAZGXVgbhlzIO/ZHyEvWKthVNiDIUsYfSD9mGKg9JhRoQiYauFlmMfhjlho4cSYY2H5w==",
    "dXyYynWKmHh0zphPdL2YtnRLmM90npkSdG+Zn3QZmcBz5ZjocyyZc3LLmM5zIJiDcoKYL3K6mJlxjphKcX+X4HDdl45xAZctcI+XN3BdmB5v95gEcBKXOW+KluxuapedbZ6XS20dl9VsXJdPa/yXfmzQmLpszJm4asWZHGk2l9lpMJYbaNeV+mmPlENpWpMiaZ6Ti2q/kepsPZHVbKGQcW+IjddxMYuZdX2KFXXni352o4vzdqCMpXdAjal4V41JeHuNxnkgjc15q41MeuWOgXtRjmZ7Zo2lfIyNRn01jaV97oz/fy2NPH26joN+m4+ufsaSDn6Mkcl9I5IEfG6RP3vnkTt7eJHSexWRoHlolEZ4ipTid9uUw3gblXJ3zZWNd6uWbXgWlsZ3KpbOdqyXPXdkmFR285gwdg2Y7HV8mMo=",
    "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",
    "Tby56k3BuqhOa7t4Th674U4gvldOmb63Tn2/uU7SwBxOfcA8TtvAbk5/wNNOxcFBTE/BlExlwIlL0MEHS/bBp0tvwjlLy8PeSwvEj0tYxONKpcZ0SUbGZkk9xxNI0cbWSNnHP0hUxz5IBcfDRorGEUVIxmtFHcbTRE/GU0Rkxo1DwcafQ7XHOEK3x4hBoMeSQTnHJz8Cx2M9IMY6PMTGZzzYxu8768bBPBHHIzqex1o6j8ehOaLHvzkqxwY4JscqOC3HhzhXxkE5AMWyOQvE0jhOxGQ4wcKCOA3BmTgqwRg4vsDbOB6/qjevwA43fb9lNyy/XjdXvmM2476eNnu+GDarvdU4Br3hN++8nzhFvEw47bwwOLa8vDl5vP06Ubx3Ol67xDoAu3k6YrrAOae6DjmauVU4o7n+OO65YzgbuSI3Kbl3Noy5ADa4uLo2F7jJNge4YzZuuEg3O7kkN4i4zjczuMg3Q7h7OAq4SDiJuJs35rb5N2O22zcstmA4v7a3OYq2IjnPtow6YrZ+OmW1djj7tf45IrTwOw21BjrQtGo7XbP7Pcezpj1gsvg9p7LCPj+zoD9Ms8I/qLKHP2yxh0AEsHRAa7EBQLWwuUG7sTpCO7DGQqWw5EI4sVZCdrIzQ8myRkQTswtFK7JsRjuzKkbdsrJGvbINRy2x2khyshBJabEtSWOxckqXsXlLia9US9Svc0xJrvNNCa8yTn+ucE6HrdxPOq4cUC6tNlH3rYBSOK8kUdevkVHwsT1SorFLUt+x4lNoselTR7PdU8u0QVQEtTBTcbT1U1W1WVMRtTRTNrQ9UqK0plLWtEBR/rSyUWO0alFitNxR6bUJUWm1RVHjtbFRUrY1UZe25lEgtytQRLbYT/i3NE71ttBOkbYuTgS2SE26tWNMtLViTUK29Uz9ty9Nbre3TPO4gU2ouJZNHrl/Tby56g==",
    "bWpu/W2gb7BtF3B7bUNxIGvmcZVrTHMuapZzcmrcdCZpGnUjaGZ2F2judnhpu3W5avp2WGq7d9psAHhPasd4kWkfd6JopnhxaPp6CWgaeuNnMnpdZtx6i2cAe4BoIXxUZr98nGW+fdJkuX3qYv59IGKdfCZg1nz6YON8aWA9fGBf53tUXsB7Y18QemZecnpBXql4dV4Yd0ZegXbEXXd271zmdpRdWHVxXSl0ol2+dEhduHSTXmZ0h19ndcJfVXQnX9Vz8V93c+FfeHNrX+BzZGBjco9htHKTY3FwYmREcPNlDXC2ZPhwaGYBb4tme3AgZqxvxmeDcA1nlnCjaIpwA2kNcF9q5XA8azFv3mvYb+hslnCibORwlWzYb81tam79",
    "keKPFJIkkAuRGpCBkGiRU4+dkZ+QIJB9j+CQT46CkJKODZF7jxOSKI5ykmeOv5KyjmOTQI2SkvCNeJIpjQORzox2kp+M7pLPjQuT3Iy/lAqMaZO4i3uUPooRk+6JuZRNiWKT94mCk4SI7ZN0iM+Sy4eZkmGIPpE4h5WP5IgIj36IU44IiTiNAIbri8CGtItFh6SJ8oX+iQ6GcoguhgmHPocHhtOIHoeQiW+Hq4p9hy2LQYYoi8qGM4sJh7KLFYhOjPOIu42tiUSOM4ukj52L2JDfiyiR0ItXkiKMipFijdOR4o8U",
    "m7SZiprCmama/5qxmhSbo5jWm0WX/5wcljyctJc2ndCWMp3qlWyee5S4n7CT5Z/jlC+g5JOjoeOSjqIskWahiY/eoeOPbaBYj/+fv4/ynjWQWZ3Qj5uc25BbnOWQppyCjtab844tnH2OAZscjuSY344kmH2NVZccjS2ViYxWlQCLFJTfiyqUiIxRk8GNC5PcjO6Sz4x2kp+NA5HOjXiSKY2SkvCOY5NAjr+Sso5ykmePE5Iojg2Re46CkJKP4JBPkCCQfY+dkZ+QaJFTkRqQgZIkkAuR4o8Ukx6Qp5LbknyTI5MKlbWS/5a1k56YJJMAmLSTMJmQlOKaUJV4mmuWi5svlyWa65iOm7SZig==",
    "U4SzEFNoselS37HiUqKxS1HwsT1R16+RUjivJFH3rYBQLq02TzquHE6HrdxOf65wTQmvMkyxryRMm63BS82tR0sKrZ1Ja6ywS1SsTUs3q+dKbqvKSfCq+0o5qnpJ9KomSlOpyUn3po1JJ6ZPSLmmjEgkpaRIaqQ9SOekfUleo8dKU6OvSjii70rooiZKEKFJSW6hJUlioY5JIaE4SUqgLUjfn5lJJp9gSK2e1EnwnqxJ7J5ESkOeSkjjnSVIvZyHSXuc2EkznDhKrZzCSqGdQEsbnWJLA5z4S8WdgU5jnPVOPp3oTr2d9U4DnftOsZ4bTgeeb08anvVP953HUFCePVFInmNRRJ7XUdqeeFMOnwdUOp7+VPagL1WZoBZWfaCSVrChhFdyoedXPaLCV5GjHFgQowJY76Q/WVKkQFlYpUNaiaWyWpKmI1kypydZQ6jFV8ipCljiqd9ZMKtJWhCr21tRrZtbd64qWuqu0Vr3r8BaJ6+2Wh6wVFlRsNJYK7DpV9OwilgOr/9W5q8CVnWvwlaRsEtWJ6/yVcewVFZVsSJVn7FlVY6xxlTmsZhU1rChU/iwb1N0sfhTz7ITU8SyjlR4sndUm7LJVECzM1O0stlThLMQ",
    "Nn++BzbCvX02fr0hNZC9JzUTvZY0670nNFa9DTQ1vDozv7w5NA+7ZTScuzUz/7pYM5a63DLoumYy3LrzMe27CjHau20xLrqlMVC8Ui/mvdUuO72sLTe80Cx0vOssi7wOLaq7Oy0GuuUt5rnzLWa53S1UuX4submYLJG48Sw3uQEsY7fOK+O4gCtzuCYrNbbNKoq27im7tmUp+bYRKYS0iCdmsm8orLF6KtmuFSyPrFEt1qubLtCqajFZqcQydaicM/2p1DL8qyczQay0Ms2uaTN/rpQ0Da9INIqvPDUar+U1e6+RNZCv5DZNr8Q3krBnN2Sw9zfgsXE3d7GzOASxxjgRsmQ6P7H/OiGyTzsFspo7CbL6OdOy3DmJsnc42bLTOQezGTnssvU6H7PxOtC0ajsNtQY6WbU3OT605jk/tYo42rWmOWW2FDmftYg6ZbV2OmK2fjnPtow5irYiOL+2tzcstmA3Y7bbN+a2+TiJuJs4CrhIN0O4ezczuMg3iLjONzu5JDZuuEg2B7hjNhe4yTa4uLo2jLkANym5dzgbuSI47rljOKO5/jmauVU5p7oOOmK6wDoAu3k6XrvEOlG8dzl5vP04try8OO28MDhFvEw377yfOAa94TZ/vgc=",
    "o+Cw/6Q/sQakc7HVpTyx66VXsmCk/rK4pZKytqWps1yk1bPIpQ20w6RUtAqjS7Shop+0V6JztKmhxbSioi603KIBtYOiU7VKonm1kaGIteyib7Y3ovC2z6KFt0ei+bf4ouu4pqI6uQ+h07iWoji39aHmt2KhWLdQoKW4Q6FYuS6gsrlzoBi7GJ39u9GdZrrXnPC67Jzcu3KcLbsxm/m8DZreu/KabbxAmkO9DZrSvSObNL3Img2+d5oyv5iZrMAvmuLAzZmhwSmZeMHfmb3B+pluwnSbQ8JPmx/DIpoyw9qah8QTmmLFPJsXxa6a4MYflmLFkZSqxeWTq8aukuPF+5Hexe2SK8W2kdTFdpDrxfqQecWJj9XF1I/4xjqPisZPjzPF5I8axySO5MaljnrHAI6fxoWOM8aVjkLGPY08xliMxsN1jB3CqIxywmWMLMGzjOrCJozlwIWMRsC8jA/AdIqrwQqKe8CsigTAsYqNwFGKNr/hiajAk4lpwFWJJ8CXiPzAGIjewKeIf8B6iOHAEIhvv4OI1r99iNu+0YmfvpmJN72Eidi9j4m4vSeKcbzzigm8jopTu8aKErssi2S67YuLuc2LCblLjCq5O4syuAyLy7h2i+y4DIzxuCeNlrdrjoe3Q49mt7iQ27emkMC3EpFrtpeQ6rZQkHi2mZBZtfiRIbW9kXu07JDetNuQW7Q9kF+zsZDis2iQjrK9kWSxtJGwsd2SP7FAks+xPpLCsDGTYrAfk4Gwb5Q0sAOUJa7qlTivUJX+rv+Wqa/DmKCvkpj7sFGZa7Bnmduv2prNsDubWa/DnPev551ssPSd3bC8nb6wNp8csIagIK/CoFewGKFJsCyhU7FtoqaxCqMVsXej4LD/",
    "S9PcF0xb3FpLzN09TKLeC0xa3sJL5t7pTG/fMk2R3vJOrN9tT8zfJlCM3/1Rqd+0UYngc1IN4KpSIuGYUp3h1lIB4nhSMuPrUc7j/1Jp5SZTquUSUoLmOFHH58lRqOjPUgLpclGa6l1Rp+r5UhjrLFH07C9Q+e0hT5TtSE7h7fFPie8UTr7wB0xw795LPvGPSibxv0lG8apItfEfSLbwUUla75dH4++CR2Tv1Udz8DpG1/BrRrTxSkcP8fpGD/KVRLnyWUUA8alErfCuRN3vsUXt73hGN+7cRe/ufkY67mpGD+3YRV7thkXk60tEqenGRXzo6ESp5+NEtudwQ8bnC0RK5ZVEa+RqRCXkDkSP48ZEu+QWRXrj7UZf42xGX+KVR2Xgwkdk3yxIC98USIbdvknS3YRKINwhStbcI0pp3DpKk9yJS9PcFw==",
    "nNdRFZ01USOddlIGnNdRFQ==",
    "nNlTsp2uVruc/lcznNlTsg==",
    "mv1a7JtiXGaaxFyemlVcXZr9Wuw=",
    "matdgZuPXjSbVV6cmatdgQ==",
    "msJ2Zpn3dT+aHXSimYx005l8dG2YynRmmRdz15hOdBOZFHLrmD9y0JfSckiYQnG9mSdx1JmmcMOaE3E1muxweptXcKmbuHAwnDRwZpw/b06bhW4Cm+ltf5uGbRCbuGyKmoJryZoFa+aaHmrxmWNqA5f0aeabhWesm4BmKpyjZcSc6WUEm8xjMZy2Ye2c7mBqnmpfMZ9NXX2fyl6eoZdf+qFRX22f316Rn3ddKZ/gXHChkFuFooRcHqK2XPOkHF4qo7teiaLvXoqidV5PooVdxqCmXUeiOV3GoiBfVKKRXo+kbF6xpKVe+6UxXsOmXWEUp4BiYqaKYwqnTmMIpo5k7KXzZMqlXGW/pIJlvaPLZtmkfWYRpS9mIKUaZl6mXWV0p+1nVKtEZ8SrRWgcqTBo5ahqahmpOGpHqHBrP6kda4+paGs4qX9r0qoCa4mqAGwOqWlr8ammbH6pFWypqbZspKmsbT+qBW00qZNt5ajSbXeoSm2Up/ZtJKcLbVqmn2ynpfFtJqX2bZimaW3DpodvK6Ycb72mmXIjpjxy06Zec2qlc3OUpXdz3KTyc4ukonPjo31zo6J/dJGhuHQvn1p0FJ3udNCdqHXAnSh1b5zHddGbr3Xem4B2fJrCdmY=",
    "qYJexKliX++oZ2HEpvJf5KakXomnnl0fqK1dq6hfXgeo+l3KqU5eCKkFXmuph15wqYJexA==",
    "qXhm0ahKZpqnfmX4p9BkgqiuY5upqGUCqd9mL6l4ZtE=",
    "rChoHqy8Z3as0WfOrChoHg==",
    "qbVpC6qEaJaq+Gjlqp9piqm1aQs=",
    "n3tMT597TLme8kywnihMGZ50TD6enktxn3tMTw==",
    "nXZNfpxPTiWbZ01nmzBMO5uIS0+b5EsfnSVL8Jz3S5Gdg0u6nh9NGp12TX4=",
    "napXaJ5fV9ad21jUnQRX+52qV2g=",
    "nmlYRJ4+WUud81jdnmlYRA==",
    "ocFYzJ78Wh6fLVhsnpBX3J7wV36e7VOtnb1QZ5xoTqiegk1QoLhPMKGPT16hnE/vorFQzqOaU1Cjd1h+oxZZNqHBWMw=",
    "pkJaOqaoWsamRVs7pdpa36ZCWjo=",
    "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",
    "emVHcHrWR3l6t0e1emVHcA==",
    "ihJhBYqfYHuKNGFDihJhBQ==",
    "jQRIzIzmRz6NNEgDjQRIzA==",
    "jCFJl4srSauJekgNiPtG8YljRfuLukWnjLJI9IwcSTaMIUmX",
    "i/FLGYtXSe+MOkm1i/FLGQ==",
    "jBBRcItVUTiII00ZiDxLOYjvS1mIH0rCiOFInYvKTDuMB0+yi3RQJYwQUXA=",
    "jXdTu4wyU5+MUFMYi75RsIwcUZqNd1O7",
    "i6hggYrFYSKK9WBnjBZfmouoYIE=",
    "h9dBNIe/QbOHkEFmh9dBNA==",
    "h/BCdYeIQyyHNkKsh/BCdQ==",
    "hBFEhoOURIWDmEPRhC9D34QRRIY=",
    "hixDpYcmRAGG/kTDhhlENYYsQ6U=",
    "ilVEgIiiRK2H+kQQh9dDLYi1QtuKsUSKilVEgA==",
    "hZFEkYY9RRqFYUS5hZFEkQ==",
    "istE54nIRc+I3ET+iplEpor1RLuKy0Tn",
    "h3xEVIgERKSIF0Xeh1xE54d8RFQ=",
    "iHFFXIksRgCIuUa5iENF94hxRVw=",
    "hcFFnIbQRfOHJUbDhbJGLoV9RZeFwUWc",
    "gO1IaYETSUCAsEnbf9ZJXX8hSEt96kl0e2dJfHqHSIR660dvecRHSHnXRnB68UYee1VGv3vmRql85kgpfNtHoXsBRgZ5zEZKeYFFeXiGRLR4h0PxeVdDK3tmQnN9w0Kmf0pEIH+CRWeA7Uhp",
    "gtxL+oLUTDuClkvzgtxL+g==",
    "hFpLrIQRTE+Cc0nhhFpLrA==",
    "iB1JvIfkS3+HZkxXhY9LgIMZSWeBLEWogW5EiYLaRFaD1kUTgw9G7IO1RbuEjEUrhElE3YUmRhSHVUcMiKhIqogdSbw=",
    "iB1LeIfnTMCHv0w0iB1LeA==",
    "hMlMYIXBTUmEhU2Sg3ZMnoJ6SxeCkEpUg5BMKIQcTF6Eg0wShMlMYA==",
    "i3RRu4wNUm6MIFONi8RTY4t0Ubs=",
    "johVZo5wViONJlRgjohVZg==",
    "jQZcroz6XRqMq1xtjQZcrg==",
    "cLtRJXEwUS9xkFBscnxQknLtURxziFDqc/1RtXPoUtV0NlIvdNRR+3U1UpJ1GlMndetTOXZUVF51+lT5diBVq3bWVqF3RFaGd19YKHaYWOB2gVhnde5YvnYUWaF2tFnvdkFbkneIW4h3rFxkeDRbZ3kfW5d5UVxDefdcdnpsXT15wV3eeaFdgHkhXbx4R11EeAheNHelXfN3wV/Qd19g3nezYXV4RGEueTBhg3l9Ygp4/GPUepZkiHtdZlR8jmdIfBxnn3vAZ2p7tGftetVny3q2aD54L2jgdy9p3ndQaoV2RWondotsCXXobD5ztWuJcs1sAnMHan1x1Gl2csdo4XF1aGZxzmeccoJnnHKIZoJxdmaSb8ZlhnAKZTxx7mVJcrlkynHTY/1xJ2SWcOVkIHJWY0pyEGHrc7hhZHNmX9xyMl4ndABdznNDXXFw+V4FcJVdpHEUXM1ye1zjcwZccHKYW7pxTluMcCZalnFYWMpvo1S9b8tTV3C7USU=",
    "b+mNXWyhkHFsPZHVar+R6mhkkOlk75EYZHOQ2WI+kUJgbpIRXSyUvlxelNtcY5Q7XBGUXFwCk+NcUJNFW0WRp1sGj7FaR4+aWkCPTVq/jzhado6AWcaOCFpGjddasYy8W7iL9FvDi39cyIs/XTGLtV44i+dfS4sEX02KS2DiictggoibYY2H52H8iFdidIg2Y3iHJ2PCh5RjTIeoY42IYWQMiGJkIYjbZHuI5WUuiHpleYkMZlCISWdhiF1nx4kaaDiJAmhKiCRp8YhJafCImGqCiAlrFYgQa5uIoWqUiXZqqIrfak6Lj2q7i8Bq+YtPa6WLUmuwi8hs+ov1bQqNFW3djXxvMIyrbxqNIm/pjV0=",
    "SK+ctkpDnkpJ7J5ESfCerEitntRJJp9gSN+fmUlKoC1JAKCBSTihhEluoSVKEKFJSuiiJko4ou9KU6OvSV6jx0jnpH1IaqQ9SCSk1EgkpaRIuaaMSSemT0n3po1KU6nJSfSqJko5qnpJ8Kr7Sm6ryks3q+dLVKxNSWussEsKrZ1Lza1HTK+t50yxryRMSa7zS9Svc0uJr1RKl7F5SWOxcklpsS1IcrIQRy2x2ka9sg1G3bKyRjuzKkUrsmxEE7MLQ8myRkJ2sjNCOLFWQqWw5EI7sMZBu7E6QLWwuUBrsQFABLB0P2yxhz+osoc/TLPCPj+zoD2nssI9YLL4Pcezpjxks7U60LRqOh+z8TnssvU5B7MZONmy0zmJsnc507LcOwmy+jsFspo6IbJPOj+x/zgRsmQ4BLHGN3exszfgsXE3ZLD3N5KwZzZNr8Q1kK/kNXuvkTUar+U0iq88NA2vSDN/rpQyza5pM0GstDL8qycz/anUMnWonDPjp2I2RqbfN9+nVjh/pyM656W6O6elzTy/o849PKUbPf+lAj4IpIg/baSsP52kRECNpERAzaShQpakkENfo/tD3qLlQ7af60SknqpF0Z2KRv2dE0gFnUNIr5y2",
    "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",
    "WOVAq1bGQFdW8T6xV2c+UVkWPr5ZZT+9WOVAqw==",
    "VmlDQlWpQ2xVVUMOVaJB3laqQIpYXEDnWVJApFkiQiBYMkIxVzRDN1ZpQ0I=",
    "WLVDF1g7Q61X+UMYV0BDDVgtQktZHEItWLVDFw==",
    "UjNBq1EiQtxRZESiUIZFr1BuRxdPlUcaT3JGH1AuRXRQfkR9T+FB41DEQV5STz9iU24/XFPeP/ZTwUCbUjNBqw==",
    "WeJD5Vq+RX5cLkZRW7pH91oYSiRZaEnDWftJKFl0R+Vaq0b6WXxFflopRSBZnUPyWRxDzVm8QyFZ4kPl",
    "VV1LE1SSSwdU0UoNU7dIuVO0R89ULUdLVQpHV1U0R7VUjUgPVLxIdlSXSA5VQke5VTFHUFZbRwhVtEOKV9xDHlgtRLlXfET8WDhExFgcQ75YZ0PMWNJEg1ihRahXyUXRVy1FZ1cWRctXJEVwV7NF2VimRbNZQkaGWApGrFeHR29WW0ewVh5Iv1ebSahVvUpSVV1LEw==",
    "UvVMBlNxTM9TJk0QUcdLz1HsR+JSo0hZUkZJR1M2SiVTGks+UqRLYVL1TAY=",
    "U/hLUVQITC9U50ynU/dNN1K3S3hTVkqGUqhJv1LZSWZSVklFUrFIT1HuR8xRukg1UWxHXFI/RzhTL0gSUlVHNFFlR0NRPkZ1UflFb1ImQ21SqUMTUplEBVM0RE1Sw0VfUuhF/lMeRd1S1kVYU01EVlKvRA5SwUMVUiJDRVH/QvFUDUI1VKxCh1UgQ+xUeURVVHlE11QLRL5UKUU9U65FV1Q0RUdUDkTPVIlE1lSDRF5VP0O+VVpFTFX7Rs9UJUbZU5JHMFNRSMVUf0oIU/hLUQ==",
    "WFZNYFfQTe5W7034WAhMlFaxSopX10nhV+xJelZTSFhXWEfxVyBIRlhUSOJYZkogWGFI4lcwSDxYSUb2WQZHGFhUSAdZoEa5WY5GAVj6RVlZOkQTWZNEBloYRSJZckWNWptHCVlnR9tZ7kklWVhJwloQSj5Y9UyJWaxNjVhWTWA=",
    "iKlz+ok+dUyLhXc8jO55n4qAfFuKV3wpiM19E4jjfZ2IVH32ibB+AonKfl2I8n5QihR+iIxDfmeL+373iKuBFIYQgYuFqYD1hPeA6YNCghSA+YLsgC6CuX/IgfV+xIH8fc2BWn3wgMd/hYAZfsaACH5Hf2x+5H7ufhd+R364fah+FXuSfoh7MX6iek5+93p2fth5vYBGePyAnHb2gTh274FEdnODCXa1grd16oLqdOuCUnQAgtBzf4Qqc3uFpnLZhR9xj4cOceKHKHJsh0ByB4hgcp+IonMwiDpzPogKc9iIqXP6",
    "ir11NIlUdGyKaHTqilV0rYq9dTQ=",
    "iQ996Ii0feOJRX2ziQ996A==",
    "il1+SYoCfliJ6X30iul924rBfhqLjX5Qil1+SQ==",
    "fM267X5luvZ+yLx+fkG9Pn9CvUd+sL4ifgi+SH6bv7p+S8BcfnXBdX8zwe9/fsFsgBvBmYBLwnuBGMJ/gM/C9IBUwqB/cMM/f7rEz39Uxb9/gscUff/HPnviyCB5zcgkd1HJn3RvymJz4stGcrLKvXKByZdxecm8cK/Gt3Gwxh1xVMW/cRTD1XHawuRxucI6ckTB3HF5wLpwk8DGcH7AL3D8wCRw/r74cXW+2HFvvcRywb3Tcye8p3R2vCl1DLxldkm72HatvDx2d7vgeW+71Xpfu3V7Obuxe2S7OXzNuu0=",
    "W16uM1tRrZtaEKvbWTCrSVkcqi1X06lBV/+o5llDqMVZMqcnWZWmmFpbpg5cbaYrXOel81zGpY9dqKWIXcSk5153pOtev6RXXnCjx17losZetqIfX0qiNF+gotJgGqKVX/ahel+KoXlgzqFOYJ+g6GAmoR5gdqAwYbCg02IOoCZiiKAMYlmfVmMHnxhikp7wYs6ekGKBnl5i8Z1tY+adUWQsnR1j0pz+Y/qcsmUtnI9ovZrEaM6ZrmlmmdtplplFalCY32ximWtuCprUblmby24DnPZuM53AbXqemWzlnoNsmJ7ZbVGfMGy2oZds/qMgbF6kH2xDpT9rfaYLbAynBmtKqSlroKohayCqJWsgqrprt6s2a1KrNmu+q9xqzayTa1Ssq2tHrVVsM61wbDSuRmzzrrNsArBSbAmwsWzKsMpsubJ8bViy6Gz9syhtFbPRbFm0VGxMtKBtBbUQbHu1X2yYtjxrFraaatW2E2pXtp9osLb2aCu1iWe6tYBn8LTMZwW0Vmdas8FmgLMfZgizDmU9s81kTrNyZCa0H2PKs9tkFLNFY2ex4WQUsddjx7FfY/qwzmOWsHhk17CWZamv/GW9rpplOq37ZFOttGPRrgpjea28YtuuW2LqrbZicK1LYoet5GH9rhhhGa4ZYBWtiF73rdxeua5BXeCt5VterjM=",
    "tZuytrXRs361YLNYtWezmrYVs7a1v7RWtgS0nraBtG+2BLVZtre19bYptoa1obZwtZa227UattS1vLdXtp+3E7aVt9q19rfuteu467YWuIa2Obj3te25bLagudS2krpntwK59reCujS2srsat2W7jrbbu7C3Z7vytwi8G7c8vP+4Ib1St8a9b7gTvge3kr5wt7y+qbZEv1q3dr9RtljATrbawF22gcDwtxrBBrcbway49sH2uFHDB7ivxHO4VsR4uBjFJreixUu3RMTEtL3ET7SGxQOzwMUFs9jF9LRKxgq0DsZTssrGIbLDxaiyPsWwsgPFQrAnxSyvxMSzrqLEoa5ixK2ujcVXrXXFQqxyxhir0cXWqnXGXqoRxhmnccanp6nG9qa3x4KmC8cOnvjHKZ7mxuSa4MYfmxfFrppixTyah8QTmjLD2psfwyKbQ8JPmW7CdJm9wfqZeMHfmaHBKZriwM2ZrMAvmjK/mJoNvnebNL3ImtK9I5pDvQ2abbxAmt678pv5vA2cLbsxnNy7cpzwuuydZrrXnf270aAYuxigsrlzoVi5LqCluEOhWLdQoea3YqI4t/Wh07iWojq5D6LruKai+bf4ooW3R6Lwts+ib7Y3oYi17KJ5tZGiU7VKogG1g6IutNyhxbSionO0qaKftFejS7ShpFS0CqUNtMOk1bPIpamzXKWSsrak/rK4pVeyYKUVscKkc7HVpD+xBqPRsMujN7D3oz2wbqQQsCakO6+Oo++vWKRXrzukTK7ipWSukqabrv2m57ABpvCvtqe5r6yoSbE4qCux6Kh4sZmporKnqfKya6pOsuGqBLNKqxmzgavjsoutALL+rN+yg61esnytgrHIrb2yU65ssgevKrKOsPiyL7E7saqxvLJksguyDrIgsk6yxLGNsnSyTLLnsrazVrIVtD2yubS/sfq077KZtZuytg==",
    "thGwy7aesQC2+rAFuKevhrmOr726xLDRutyxebtMsZe7gbFAvJqx4L1RsYS+FbIGvs6yAr8GsZW/gLHPv4iyRMBMsdTAn7IywgOxTcMfse/EcrHTxK+zMsRRs5TE3bP0xTizlcWltBbFkbTOxcm0aMZ1tJvGX7ZIxzK15sohto/K5bZcyva3tMzTuFvMlbjRzUW5GszIuS7Mfbn/zO66PM0AuvDMe7unzkC7uc8PvB3Qlbqn0OO7PtGAum7R+rqB0mO5rdLyuYnTOLnx1Fy51NS0unPWb7pv1re7ltY3vJ7WWb1Y1OC9A9ThvXXVlr371S6+Q9OyviTTzL7103+/B9PswJHRwMEC0X3BXNCmwU/Q7cJI0GHCes9xwhzMNcMRy/rDesr5w6LLI8QZy+PD8croxFLKysSyyn7EBspNxFjJi8RbycnEuMiexNXI9cTeyI/E/sjExXPIgMWrxjLGo8RVxmnDcsauwo3GHsCdxny+psYqvI/GW7qBxcm5yMZYuVfGELl0xOO3vMWpuCPEuLivxHO4UcMHuPbB9rcbway3GsEGtoHA8LbawF22WMBOt3a/UbZEv1q3vL6pt5K+cLgTvge3xr1vuCG9Urc8vP+3CLwbt2e78rbbu7C3ZbuOtrK7GreCujS3Arn2tpK6Z7agudS17blstjm497YWuIa167jrtfa37raVt9q2n7cTtby3V7UattS1lrbbtaG2cLYptoa2t7X1tgS1WbaWtKG1v7RWthWztrVns5q1YLNYtdGzfrWbsra17rLhtUOyA7V4sW607LD5thGwyw==",
    "evSZp3sQmmJ7gpp/e1qa23wam0R79pyQfQmcAn4wnHx9rJ1cfgSesX+WoL+AhKEtgPCi3n9ko7x+36VdflClbH4gpex+6qiRfiWov31gqkx+tKslfUerxX1ZrDd8e6zFe/+sknvNrVl7JK3UexSuy3qnrtR6D6+jekqwe3r5sSJ6IrRjemC1Bni4tSR4pbW2eQS143gmtx93GLaUdjq2lHX8tdN0dbSpc4a06XOMtWty5bVjcq617HIgteVyW7VrcfO1fnGStQlwhLVQcIC0A3FCsvdw8LKvcG2y3m/usi9wELGybwixhW91sJBvArC2btCwHG5vsB5uwK/lbkevmG55r0NtxK8kbhau1m3Trnts866zbFOuZWwzrXBrR61Va1Ssq2rNrJNrvqvca1KrNmu3qzZrIKq6ayCqJWugqiFrSqkpbAynBmt9pgtsQ6U/bF6kH2z+oyBstqGXbVGfMGyYntls5Z6DbXqemW4pndVuWZvLbgqa1GzEmfJs0Ji6a/yXfmxcl09tHZfVbZ6XS25ql51vipbscBKXOW/3mARwXZgecI+XN3EBly1w3ZeOcX+X4HGOmEpyupiZcoKYL3MgmINyy5jOcyyZc3PlmOh0GZnAdG+Zn3SemRJ0S5jPdL2YtnTOmE91iph4dV6Y+nXmmTF1mJmkddWaE3ZAmat19Jl3dieZKnesmX14H5n0eWqZCHl7mWF69Jmn",
    "P4zop0BR6bM/XOuSPW/sUDzr7PA9Fe1SPFXtjzx47dw7dO2EOz/uUjm37m45B+4DN1nucDcC7hc2IO5UNhvtpDWG7XY0eu3iM/vtsjQa7fMzc+56MjjuSjGV7cIwgu3cL/btDi657NouqexoLfvsQS4A6z8taOqXLUDpoC2Z6cUuL+lJLhHoSi2v6D0uNOeDLITm+iys5n0sIOZaK+7lOCuP5QQr1+R1KmrjLSq44wAql+JtKxXiJSq74ZArFeESK1HhWyuC4MorBuBbK0XgLCsD38sra9+BKz7fQCvB3yYriN6ULLLeaSyY3eItAd22Lj3eui873igvdd6xMCLekzBC3v0xNN8zMaXe2jGN3egza9zUM5ncODQ/3Dk1q9ttNZLanjbY2is2wdmvN7/ZkTfM2kU4LdpSOBrbFDec21U4Bdt1N0jcLzbj2902YdxxNgPeaTZU3xY2J+A2NqTgSzcF4VQ3kODTN43hbjhg4XI4w+DwORXhhTlp4SE5++E4Ogfh/Dmi4h856uIXOdDiqzqq4sg67uMyOm3jpzrl40I7D+QtPAnklzvJ5iM8XuZlPGPnOD0o52U81ueVPhXnRD7c59g+ueh2Px/o7T+M6Kc=",
};

// Render area centers in a local equirectangular projection (lat, lon).
class AreaMap : public QWidget {
    QPointF center, origin, press, prev;
    double span=25, radius=10;
    bool moved=false;
    QMap<QString,int> pins;
    QVector<QPolygonF> districts;
    QString home;
    QMap<QString,int> markers;
    QSet<QString> clusters;
    QString markerAt(QPointF pos) const {
        for(auto it=markers.cbegin();it!=markers.cend();++it)
            if(QLineF(pos,screen(areas.value(it.key()))).length()<13) return it.key();
        return {};
    }
    double scale() const { return qMin(width(),height())/span; }
    QPointF screen(QPointF a) const {
        return QPointF(width()/2.,height()/2.) +
               QPointF((a.y()-center.y())*101.6,(center.x()-a.x())*111.2)*scale();
    }
    void shift(QPointF delta) {
        center += QPointF(delta.y()/111.2,-delta.x()/101.6)/scale();
        update();
    }
    QString nearest(QPointF point) const {
        double best=17;
        QString hit;
        for(auto it=areas.cbegin();it!=areas.cend();++it) {
            double d=QLineF(point,screen(it.value())).length();
            if(d<best) {best=d;hit=it.key();}
        }
        return hit;
    }
public:
    std::function<void(QString)> select;
    AreaMap() {
        setMinimumSize(310,330);
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        setMouseTracking(true);
        setCursor(Qt::OpenHandCursor);
        for(auto data:outlines) {
            QByteArray raw=QByteArray::fromBase64(data);
            QPolygonF polygon;
            for(int i=0;i+3<raw.size();i+=4)
                polygon << QPointF(20.1+qFromBigEndian<quint16>(raw.constData()+i+2)/10000.,
                                   87+qFromBigEndian<quint16>(raw.constData()+i)/10000.);
            districts.append(polygon);
        }
    }
    void setResults(QString area,int km,QMap<QString,int> counts) {
        bool reset=home!=area || radius!=km;
        home=area; origin=areas.value(area); radius=km; pins=counts;
        if(reset) fit();
        update();
    }
    void fit() {
        center=origin; span=radius>=700?810:radius*2.55;
        if(radius>=700) center={23.65,90.4};
        update();
    }
    void focusArea(QString a){center=areas.value(a);span=qMin(span,28.);update();}
    void zoom(double factor) {span=qBound(3.,span*factor,1200.);update();}
    void wheelEvent(QWheelEvent *e) override {
        auto offset=e->position()-screen(center);
        double old=span;
        zoom(e->angleDelta().y()>0?.75:1.333333);
        shift(offset*(1-old/span));
        e->accept();
    }
    void mousePressEvent(QMouseEvent *e) override {
        press=prev=e->position();moved=false;setCursor(Qt::ClosedHandCursor);
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        if(e->buttons()&Qt::LeftButton) {
            if(QLineF(press,e->position()).length()>4) moved=true;
            shift(e->position()-prev);prev=e->position();
        } else {
            auto marker=markerAt(e->position());
            auto area=marker.isEmpty()?nearest(e->position()):marker;
            if(clusters.contains(marker)) {
                setCursor(Qt::PointingHandCursor);
                setToolTip("Click to zoom into grouped results");return;
            }
            setCursor(area.isEmpty()?Qt::OpenHandCursor:Qt::PointingHandCursor);
            setToolTip(area.isEmpty()?"Drag to pan or scroll to zoom":area+" • Click to center search");
        }
    }
    void mouseReleaseEvent(QMouseEvent *e) override {
        setCursor(Qt::OpenHandCursor);
        auto marker=markerAt(e->position());
        if(!moved && clusters.contains(marker)) {
            center=areas.value(marker);zoom(.35);return;
        }
        auto area=marker.isEmpty()?nearest(e->position()):marker;
        if(!moved && !area.isEmpty() && select) select(area);
    }
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath clip;clip.addRoundedRect(rect(),12,12);p.setClipPath(clip);
        p.fillRect(rect(),QColor("#dcecf1"));
        p.setBrush(QColor("#f1f5ec"));p.setPen(QPen(QColor("#b6cebf"),1.1));
        QTransform transform(0,-111.2*scale(),101.6*scale(),0,screen({0,0}).x(),screen({0,0}).y());
        for(const auto &shape:districts) p.drawPolygon(transform.map(shape));
        double r=radius*scale();
        if(radius<700) {
            p.setBrush(QColor(42,127,155,22));p.setPen(QPen(QColor("#43869a"),1.6,Qt::DashLine));
            p.drawEllipse(screen(origin),r,r);
        }
        QVector<QRectF> occupied;
        markers.clear();clusters.clear();
        for(auto it=pins.cbegin();it!=pins.cend();++it) {
            auto pt=screen(areas.value(it.key()));
            if(!rect().contains(pt.toPoint())) continue;
            QString anchor=it.key();
            for(auto other=markers.cbegin();other!=markers.cend();++other)
                if(QLineF(pt,screen(areas.value(other.key()))).length()<25) {
                    anchor=other.key();clusters.insert(anchor);break;
                }
            markers[anchor]+=it.value();
        }
        auto names=areas.keys();
        auto rank=[&](const QString &a){return markers.contains(a)?3:a==home?2:!a.contains(',')?1:0;};
        std::stable_sort(names.begin(),names.end(),[&](auto a,auto b){return rank(a)>rank(b);});
        p.setFont(QFont("Segoe UI",9,QFont::DemiBold));
        for(const auto &a:names) {
            auto xy=screen(areas.value(a));
            if(!rect().contains(xy.toPoint())) continue;
            bool mark=markers.contains(a) || (a==home && !pins.contains(a));
            if(!mark && pins.contains(a)) continue;
            double size=mark?12:3;
            if(!mark && span>250 && a.contains(',')) continue;
            QString text=clusters.contains(a)?QString("Zoom in"):a.section(',',0,0);
            QRectF box(xy.x()+size+3,xy.y()-10,p.fontMetrics().horizontalAdvance(text)+9,20);
            if(box.right()>width()) box.moveRight(xy.x()-size-3);
            QRectF dot(xy.x()-size,xy.y()-size,size*2,size*2);
            auto overlaps=[&](QRectF b){for(auto t:occupied) if(t.intersects(b)) return true; return false;};
            if(!markers.contains(a) && overlaps(dot)) continue;
            p.setBrush(QColor(pins.contains(a)?"#c92446":mark?"#165672":"#70938d"));
            p.setPen(QPen(Qt::white,mark?2:1));p.drawEllipse(xy,size,size);
            if(mark) {
                p.setPen(Qt::white);
                p.drawText(dot,Qt::AlignCenter,pins.contains(a)?QString::number(markers.value(a)):"•");
            }
            occupied.append(dot);
            if(!overlaps(box)) {
                p.setPen(Qt::NoPen);p.setBrush(QColor(255,255,255,205));
                p.drawRoundedRect(box,4,4);p.setPen(QColor("#214452"));p.drawText(box,Qt::AlignCenter,text);
                occupied.append(box);
            }
        }
        double units=pow(10.,floor(log10(85/scale())));
        if(units*5*scale()<85) units*=5;
        else if(units*2*scale()<85) units*=2;
        p.setPen(QPen(QColor("#214452"),2));
        p.drawLine(14,height()-12,14+int(units*scale()),height()-12);
        p.drawText(14,height()-17,QString::number(units)+" km");
    }
};

class Window : public QMainWindow {
    Store &store;
    QScrollArea *scroll = new QScrollArea;
    QVBoxLayout *body;

    QString searchArea,searchBlood;
    int searchRadius=10;
    enum Page { Login, Signup, Search, Queue, Post, Account };

    QLabel *label(QString text, QString style = {}) {
        auto l = new QLabel(text);
        l->setTextFormat(Qt::PlainText);
        l->setWordWrap(true);
        l->setObjectName(style);
        l->setTextInteractionFlags(Qt::TextSelectableByMouse);
        return l;
    }
    QPushButton *button(QString text, std::function<void()> action, QString style="primary") {
        auto b = new QPushButton(text);
        b->setObjectName(style);
        b->setCursor(Qt::PointingHandCursor);
        connect(b,&QPushButton::clicked,this,[this,action]{
            try { action(); }
            catch (const QString &e) { QMessageBox::warning(this,"LifeLink",e); }
        });
        return b;
    }
    QVBoxLayout *card() {
        auto box = new QFrame;
        box->setObjectName("card");
        auto layout = new QVBoxLayout(box);
        layout->setContentsMargins(24,20,24,20);
        layout->setSpacing(13);
        body->addWidget(box);
        return layout;
    }
    QComboBox *combo(QStringList items, QString current = {}) {
        auto c = new QComboBox;
        c->addItems(items);
        if (!current.isEmpty()) c->setCurrentText(current);
        c->setMaxVisibleItems(10);
        return c;
    }
    QComboBox *location(QString current) {
        auto c = combo(areas.keys(), current.isEmpty() ? "Dhaka" : current);
        c->setEditable(true);
        c->setInsertPolicy(QComboBox::NoInsert);
        c->completer()->setCompletionMode(QCompleter::PopupCompletion);
        c->completer()->setFilterMode(Qt::MatchContains);
        c->completer()->setCaseSensitivity(Qt::CaseInsensitive);
        c->lineEdit()->setPlaceholderText("Type to find an area");
        return c;
    }
    QLineEdit *input(QString value, QString hint, int limit=80) {
        auto edit = new QLineEdit(value);
        edit->setMaxLength(limit);
        edit->setPlaceholderText(hint);
        return edit;
    }
    QFormLayout *form(QVBoxLayout *box) {
        auto f = new QFormLayout;
        f->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        f->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        f->setVerticalSpacing(12);
        f->setHorizontalSpacing(18);
        box->addLayout(f);
        return f;
    }
    void login() {
        auto box = card();
        box->addWidget(label("Sign in","heading"));
        box->addWidget(label("Use your donor or recipient account on this computer.","hint"));
        auto phone = input({},"01XXXXXXXXX",20);
        auto pass = input({},"Password",128);
        pass->setEchoMode(QLineEdit::Password);
        box->addWidget(label("Mobile number"));
        box->addWidget(phone);
        box->addWidget(label("Password"));
        box->addWidget(pass);
        auto submit = button("Sign in",[=]{
            store.login(phone->text(),pass->text());
            page(store.profile().donor ? Queue : Search);
        });
        connect(pass,&QLineEdit::returnPressed,submit,&QPushButton::click);
        box->addWidget(submit);
        box->addWidget(button("Create an account",[this]{page(Signup);},"secondary"));
        box->addWidget(button("Explore the demo",[this]{store.preview();page(Search);},"active"));
        box->addWidget(label("Try the map with fictional records. The demo is cleared when you sign out.","hint"));
        phone->setFocus();
    }
    void account(bool signup, Profile p) {
        auto box = card();
        box->addWidget(label(signup?"Create an account":"My profile","heading"));
        auto f = form(box);
        auto role = combo({"Recipient","Donor"},p.donor?"Donor":"Recipient");
        role->setEnabled(signup);
        f->addRow("Account type",role);
        auto name = input(p.name,"Full name");
        auto phone = input(p.phone,"01XXXXXXXXX",20);
        auto area = location(p.area);
        auto pass = input({},"At least 8 characters",128);
        pass->setParent(box->parentWidget());
        pass->setEchoMode(QLineEdit::Password);
        f->addRow("Name",name);
        f->addRow("Mobile number",phone);
        f->addRow("Area",area);
        if (signup) f->addRow("Password",pass);
        else pass->hide();
        auto blood = combo(groups,p.group);
        auto last = input(p.last,"YYYY-MM-DD (optional)",10);
        auto available = new QCheckBox("Available to donate");
        available->setChecked(p.available);
        f->addRow("Blood group",blood);
        f->addRow("Last donation",last);
        f->addRow("",available);
        auto hint = label("When available, your name, area and number appear in matching searches.","hint");
        box->addWidget(hint);
        auto toggle = [=](int index){
            f->setRowVisible(blood,index==1);
            f->setRowVisible(last,index==1);
            f->setRowVisible(available,index==1);
            hint->setVisible(index==1);
        };
        toggle(role->currentIndex());
        connect(role,&QComboBox::currentIndexChanged,this,toggle);
        box->addWidget(button(signup?"Create account":"Save profile",[=]{
            bool donor = role->currentIndex()==1;
            store.save({name->text(),phone->text(),area->currentText(), donor?blood->currentText():QString(),
                        donor?last->text():QString(),donor,available->isChecked()},pass->text());
            page(donor?Queue:Search);
            statusBar()->showMessage(signup?"Account created":"Profile saved",3500);
        }));
        if (signup) box->addWidget(button("Back to sign in",[this]{page(Login);},"secondary"));
    }
    void findOrPost(bool posting, Profile p) {
        if(!posting) { explore(p,false); return; }
        auto box = card();
        box->addWidget(label(posting?"New blood request":"Find donors","heading"));
        auto f = form(box);
        auto blood = combo(groups,searchBlood);
        auto area = location(searchArea.isEmpty()?p.area:searchArea);
        f->addRow("Blood group",blood);
        f->addRow("Area",area);
        if (posting) {
            auto phone = input(p.phone,"01XXXXXXXXX",20);
            phone->setReadOnly(store.demo);
            auto priority = combo({"Normal","Urgent"});
            auto note = input({},"Optional details, up to 160 characters",160);
            f->addRow("Contact",phone);
            f->addRow("Priority",priority);
            f->addRow("Note",note);
            box->addWidget(label("Your contact number and note will be visible to signed-in users until you close the request.","hint"));
            box->addWidget(button("Post request",[=]{
                store.post(blood->currentText(),area->currentText(),phone->text(),note->text(),priority->currentIndex()==1);
                page(Queue);
            }));
            return;
        }
    }
    void queuePage(Profile p) {explore(p,true);}
    void explore(Profile p,bool queue) {
        auto panel=card();
        auto top=new QHBoxLayout;
        panel->addLayout(top);
        top->addWidget(label(queue?"Blood requests":"Find donors","heading"),1);
        if(p.donor) {
            auto available=new QCheckBox("Available to donate");
            available->setChecked(p.available);
            connect(available,&QCheckBox::clicked,this,[this,available](bool on){
                try {auto current=store.profile();current.available=on;store.save(current);}
                catch(const QString &e){available->setChecked(!on);QMessageBox::warning(this,"LifeLink",e);}
            });
            top->addWidget(available);
        } else top->addWidget(button("New blood request",[this]{page(Post);}));
        auto filters=new QGridLayout;
        panel->addLayout(filters);
        auto blood=combo(queue?QStringList{"All groups"}+groups:groups,queue?QString():searchBlood);
        auto area=location(searchArea.isEmpty()?p.area:searchArea);
        auto radius=combo(radii,QString::number(queue?700:searchRadius));
        radius->setItemText(radius->count()-1,"All areas");
        auto keyword=input({},queue?"Area, phone, note":"Name, area or number");
        auto order=combo(queue?QStringList{"Urgent first","Nearest first","Newest first"}:
                               QStringList{"Nearest first","Name A–Z","Area A–Z"});
        auto scope=combo({"All open","Urgent only","Normal only","My open","My history"});
        auto run=button("Search",[]{});
        QStringList captions{"Blood group","Search center","Radius (km)","Keyword","Sort by","Requests"};
        QList<QWidget*> fields{blood,area,radius,keyword,order,scope};
        for(int i=0;i<(queue?6:5);++i) {
            filters->addWidget(label(captions[i],"hint"),0,i);
            filters->addWidget(fields[i],1,i);
        }
        if(!queue) {delete scope;scope=nullptr;}
        filters->setColumnStretch(1,3);
        filters->setColumnStretch(3,3);
        filters->addWidget(run,1,queue?6:5);
        auto content=new QHBoxLayout;
        panel->addLayout(content);
        auto left=new QVBoxLayout;
        auto right=new QVBoxLayout;
        content->addLayout(left,11);
        content->addSpacing(6);
        content->addLayout(right,10);
        auto summary=label({},"strong");
        auto expand=button("Widen radius",[=]{radius->setCurrentIndex(radius->currentIndex()+1);},"secondary");
        auto heading=new QHBoxLayout;
        heading->addWidget(summary,1);
        heading->addWidget(expand);
        left->addLayout(heading);
        auto list=new QListWidget;
        list->setMinimumSize(370,330);
        list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        list->setSpacing(2);
        left->addWidget(list,1);
        auto map=new AreaMap;
        auto toolbar=new QHBoxLayout;
        right->addLayout(toolbar);
        toolbar->addWidget(label("Area map","strong"),1);
        toolbar->addWidget(button("−",[map]{map->zoom(1.5);},"secondary"));
        toolbar->addWidget(button("+",[map]{map->zoom(2./3);},"secondary"));
        toolbar->addWidget(button("Recenter",[map]{map->fit();},"secondary"));
        right->addWidget(map,1);
        auto tips=label("Select a place to search there. Red pins count matches. Drag to pan.","hint");
        right->addWidget(tips);
        auto attribution=label("Districts © BBS & OCHA ROAP via geoBoundaries • CC BY 3.0 IGO","hint");
        right->addWidget(attribution);
        auto actions=new QHBoxLayout;
        left->addLayout(actions);
        auto copy=button("Copy number",[=]{
            if(auto row=list->currentItem()) {
                QApplication::clipboard()->setText(row->data(Qt::UserRole).toString());
                statusBar()->showMessage("Contact copied",2200);
            }
        },"secondary");
        auto show=button("Center here",[=]{
            if(auto row=list->currentItem()) map->focusArea(row->data(Qt::UserRole+1).toString());
        },"secondary");
        actions->addWidget(copy);actions->addWidget(show);
        auto more=new QHBoxLayout;
        left->addLayout(more);
        auto find=button("Find donors",[=]{
            if(auto row=list->currentItem()) {
                searchArea=row->data(Qt::UserRole+1).toString();
                searchBlood=row->data(Qt::UserRole+2).toString();
                page(Search);
            }
        },"active");
        auto close=[=](bool done){
            if(!list->currentItem()) return;
            int id=list->currentItem()->data(Qt::UserRole+3).toInt();
            if(QMessageBox::question(this,"Close request",done?"Mark this request as fulfilled?":"Cancel this request?")==QMessageBox::Yes){
                store.closeRequest(id,done);run->click();
            }
        };
        auto fulfill=button("Fulfilled",[=]{close(true);},"secondary");
        auto cancel=button("Cancel request",[=]{close(false);},"secondary");
        more->addWidget(find);more->addWidget(fulfill);more->addWidget(cancel);
        auto selection=[=]{
            auto row=list->currentItem();
            if(row && !row->data(Qt::UserRole).isValid()) row=nullptr;
            bool own=row && row->data(Qt::UserRole+3).toInt()>0;
            copy->setEnabled(row && !store.demo);
            show->setEnabled(row);
            fulfill->setVisible(own);cancel->setVisible(own);
            find->setVisible(queue && !p.donor && row);
        };
        connect(list,&QListWidget::currentRowChanged,panel->parentWidget(),selection);
        auto refresh=[=]{
            list->clear();
            QString center=area->currentText().trimmed(), group=blood->currentText();
            int km=radii.at(radius->currentIndex()).toInt();
            expand->setEnabled(km<700);
            if(!areas.contains(center)) {
                summary->setText("Choose an area from the suggestions");
                map->setResults(p.area,km,{});
                selection();return;
            }
            searchArea=center;
            if(!queue){searchBlood=group;searchRadius=km;}
            QString filter=keyword->text().trimmed();
            QMap<QString,int> counts;
            auto add=[&](QString title,QString place,QString phone,QString bloodType,double distance,QString note,int id){
                counts[place]++;
                QString info=place+"   •   "+QString::number(distance,'f',1)+" km   •   "+phone;
                auto item=new QListWidgetItem(list);
                item->setData(Qt::UserRole,phone);item->setData(Qt::UserRole+1,place);
                item->setData(Qt::UserRole+2,bloodType);item->setData(Qt::UserRole+3,id);
                auto widget=new QWidget;
                auto row=new QHBoxLayout(widget);row->setContentsMargins(10,8,8,8);
                auto badge=label(bloodType,"badge");
                badge->setAlignment(Qt::AlignCenter);badge->setFixedSize(48,42);
                row->addWidget(badge);
                auto lines=new QVBoxLayout;
                lines->setSpacing(3);row->addLayout(lines,1);
                lines->addWidget(label(title,"result"));
                lines->addWidget(label(info,"hint"));
                if(!note.isEmpty()) lines->addWidget(label(note,"hint"));
                widget->setAttribute(Qt::WA_TransparentForMouseEvents);
                auto measure=[=]{
                    int width=qMax(220,list->viewport()->width()-110);
                    int h=0;
                    for(auto l:widget->findChildren<QLabel*>()) if(l!=badge)
                        h+=qMax(l->fontMetrics().height(),l->heightForWidth(width))+5;
                    item->setSizeHint(QSize(0,h+24));
                };
                measure();
                
                list->setItemWidget(item,widget);
            };
            if(queue) {
                int mode=scope->currentIndex();
                auto rows=store.requests(mode==4);
                auto kmTo=[&](Request a){return distanceKm(areas.value(center),areas.value(a.area));};
                if(order->currentIndex()==1)
                    std::stable_sort(rows.begin(),rows.end(),[&](auto a,auto b){return kmTo(a)<kmTo(b);});
                if(order->currentIndex()==2)
                    std::sort(rows.begin(),rows.end(),[](auto a,auto b){return a.id>b.id;});
                for(const auto &r:rows) {
                    if((blood->currentIndex() && r.group!=group) || (mode==1 && !r.urgent) ||
                       (mode==2 && r.urgent) || (mode==3 && !store.owns(r)) ||
                       (km<700 && kmTo(r)>km) || !(r.area+" "+r.phone+" "+r.note).contains(filter,Qt::CaseInsensitive)) continue;
                    QString title=(mode==4?r.state:r.urgent?"Urgent":"Normal")+ "   •   "+r.created;
                    if(store.owns(r) && mode!=4) title+="   •   Yours";
                    add(title,r.area,r.phone,r.group,kmTo(r),r.note,store.owns(r)&&mode!=4?r.id:0);
                }
            } else {
                auto rows=store.search(group,center,km==700?1000:km);
                if(order->currentIndex()) std::stable_sort(rows.begin(),rows.end(),[=](auto a,auto b){
                    return order->currentIndex()==1?a.name.toLower()<b.name.toLower():a.area<b.area;
                });
                for(auto m:rows) if((m.name+" "+m.area+" "+m.phone).contains(filter,Qt::CaseInsensitive))
                    add(m.name,m.area,m.phone,group,m.km,{},0);
            }
            int count=list->count();
            summary->setText(QString::number(count)+(queue?" requests":" available donors")+"   •   "+QString::number(counts.size())+" areas");
            if(count) list->setCurrentRow(0);
            else {
                auto empty=new QListWidgetItem(queue?"No matching requests. Try different filters.":
                    "No matching donors. Widen the radius,\nchange filters or post a blood request.",list);
                empty->setFlags(Qt::NoItemFlags);empty->setSizeHint({0,90});empty->setTextAlignment(Qt::AlignCenter);
            }
            selection();
            map->setResults(center,km,counts);
        };
        connect(run,&QPushButton::clicked,list,[=]{
            try {refresh();} catch(const QString &e){QMessageBox::warning(this,"Search",e);}
        });
        for(auto c:{blood,area,radius,order}) connect(c,&QComboBox::currentTextChanged,run,&QPushButton::click);
        if(queue) connect(scope,&QComboBox::currentIndexChanged,run,&QPushButton::click);
        connect(keyword,&QLineEdit::textChanged,run,&QPushButton::click);
        map->select=[=](QString a){area->setCurrentText(a);map->fit();};
        panel->addWidget(label("Distances use area centers. Availability is self-reported. Select a result to see contact actions.","hint"));
        run->click();
    }

public:
    explicit Window(Store &s) : store(s) {
        setWindowTitle("LifeLink");
        resize(1140,850);
        setMinimumSize(540,450);
        setStyleSheet(R"CSS(
            QWidget { font: 14px "Segoe UI", sans-serif; color:#212d40; }
            QMainWindow, QScrollArea, QWidget#canvas { background:#f5f7fa; border:none; }
            QFrame#card { background:white; border:1px solid #e2e6ec; border-radius:16px; }
            QLabel#brand { font-size:25px; font-weight:700; }
            QLabel#heading { font-size:22px; font-weight:650; }
            QLabel#hint { color:#58687d; font-size:13px; }
            QLabel#strong, QLabel#urgent { font-size:17px; font-weight:600; }
            QLabel#urgent { color:#bd2041; }
            QPushButton { border-radius:8px; background:#c92446; color:white; padding:10px 16px; font-weight:600; }
            QPushButton:hover { background:#aa1836; }
            QPushButton#secondary { background:#edf1f6; color:#33445d; }
            QPushButton#secondary:hover { background:#e0e6ef; }
            QPushButton#active { background:#fce5ea; color:#b31c3b; }
            QPushButton:focus { border:1px solid #542034; }
            QLineEdit, QComboBox { background:white; border:1px solid #ccd4df; border-radius:7px; padding:7px 10px; min-height:20px; }
            QLineEdit:focus, QComboBox:focus { border-color:#c92446; }
            QComboBox QLineEdit { padding:0; border:none; }
            QAbstractItemView { background:white; alternate-background-color:#f6f8fb; selection-background-color:#ffe5ec; selection-color:#801430; }
            QListWidget { border:0; outline:0; }
            QListWidget::item { background:#f6f8fa; border-radius:10px; border:1px solid #edf0f3; }
            QListWidget::item:selected { background:#fff4f5; border:1px solid #d74962; }
            QListWidget::item:hover { border:1px solid #b1c4cf; }
            QLabel#badge {background:#fbe2e7; color:#b61d40; font-size:16px; font-weight:700; border-radius:11px;}
            QLabel#result {font-size:14px;font-weight:600;}
            QHeaderView::section { background:#edf1f6; border:0; padding:6px; }
        )CSS");
        setCentralWidget(scroll);
        scroll->setWidgetResizable(true);
        page(Login);
    }
    void page(Page which) {
        bool signedIn = which!=Login && which!=Signup;
        Profile p = signedIn ? store.profile() : Profile{};
        if (auto old = scroll->takeWidget()) old->deleteLater();
        auto canvas = new QWidget;
        canvas->setObjectName("canvas");
        auto outer = new QHBoxLayout(canvas);
        auto column = new QWidget;
        column->setMaximumWidth(which==Search || which==Queue ? 1140 : signedIn?640:500);
        outer->addWidget(column);
        body = new QVBoxLayout(column);
        body->setSpacing(14);
        if (!signedIn) body->addStretch();
        auto header = new QHBoxLayout;
        body->addLayout(header);
        auto logo = new QLabel;
        QPixmap icon(80,80);
        icon.fill(Qt::transparent);
        QPainter painter(&icon);
        painter.setRenderHint(QPainter::Antialiasing);
        QPainterPath drop;
        drop.moveTo(40,3);
        drop.cubicTo(32,17,10,36,10,49);
        drop.cubicTo(10,88,70,88,70,49);
        drop.cubicTo(70,36,48,17,40,3);
        painter.fillPath(drop,QColor("#c92446"));
        painter.setPen(QPen(Qt::white,5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
        painter.drawPolyline(QPolygonF{{19,49},{31,49},{37,36},{44,59},{50,49},{61,49}});
        painter.end();
        setWindowIcon(QIcon(icon));
        logo->setPixmap(icon.scaled(40,40,Qt::KeepAspectRatio,Qt::SmoothTransformation));
        header->addWidget(logo);
        header->addWidget(label("LifeLink","brand"));
        header->addStretch();
        if (signedIn) {
            auto identity=label(store.demo?"Demo • Fictional records":p.name.left(32)+"   /   "+(p.donor?"Donor":"Recipient"),"hint");
            identity->setWordWrap(false);
            header->addWidget(identity);
            header->addWidget(button("Sign out",[this]{store.logout();statusBar()->clearMessage();searchArea.clear();searchBlood.clear();searchRadius=10;page(Login);},"secondary"));
            auto nav = new QHBoxLayout;
            body->addLayout(nav);
            auto tab = [=](QString text,Page target){
                nav->addWidget(button(text,[this,target]{page(target);},which==target?"active":"secondary"));
            };
            if (!p.donor) tab("Find donors",Search);
            tab("Requests",Queue);
            if(!store.demo) tab("Profile",Account);
        } else header->addWidget(label("Local database","hint"));
        switch (which) {
        case Login: login(); break;
        case Signup: case Account: account(which==Signup,p); break;
        case Search: case Post: findOrPost(which==Post,p); break;
        case Queue: queuePage(p); break;
        }
        auto footer = label("For coursework only. A medical professional must confirm compatibility and eligibility.","hint");
        footer->setAlignment(Qt::AlignCenter);
        body->addWidget(footer);
        body->addStretch();
        scroll->setWidget(canvas);
        scroll->verticalScrollBar()->setValue(0);
    }
};

void test(Store &s) {
    require(areas.size()==571,"Unexpected area count");
    QString origin="Mirpur, Dhaka", other="Gulshan, Dhaka", pw="test-only";
    s.save({"Far","01700000001",other,"B+","",true,true},pw);
    s.logout();
    s.save({"Near","01700000002",origin,"B+","",true,true},pw);
    s.logout();
    s.save({"Recipient","01700000003",origin,"","",false,false},pw);
    auto matches = s.search("B+",origin,10);
    require(matches.size()==2 && matches.front().name=="Near" && matches.last().km>5,"Distance sort failed");
    require(s.search("B+",origin,5).size()==1 && s.search("B-",origin,10).isEmpty(),"Filter failed");
    s.post("B+",origin,"01700000003","first",false);
    s.post("B+",origin,"01700000003","second",true);
    s.post("B+",origin,"01700000003","third",true);
    auto rows = s.requests();
    require(rows.size()==3 && rows[0].note=="second" && rows[1].note=="third","Queue failed");
    s.reopenForTest();
    bool rejected=false;
    try { s.login("01700000002","incorrect"); } catch (const QString &) { rejected=true; }
    require(rejected,"Invalid password accepted");
    s.login("+8801700000002",pw);
    auto p=s.profile();
    p.available=false;
    s.save(p);
    rejected=false;
    try { s.closeRequest(rows[0].id,true); } catch (const QString &) { rejected=true; }
    require(rejected,"Ownership check failed");
    s.login("01700000003",pw);
    require(s.search("B+",origin,10).size()==1,"Availability failed");
    s.closeRequest(rows[0].id,true);
    s.closeRequest(rows[1].id,false);
    require(s.requests().size()==1 && s.requests().first().note=="first","Request closure failed");
    s.logout();
    Window w(s);
    w.show();
    QApplication::processEvents();
    auto click = [&](QString caption){
        for (auto b : w.findChildren<QPushButton*>()) {
            if (b->isVisible() && b->text()==caption) {
                b->click();
                QApplication::processEvents();
                return;
            }
        }
        throw QString("Missing button %1").arg(caption);
    };
    click("Create an account");
    w.findChild<QComboBox*>()->setCurrentIndex(1);
    require(w.findChild<QCheckBox*>()->isVisible(),"Donor signup failed");
    click("Back to sign in");
    auto fields=w.findChildren<QLineEdit*>();
    fields.first()->setText("01700000003");
    fields.last()->setText(pw);
    click("Sign in");
    click("Search");
    click("New blood request");
    click("Post request");
    require(s.requests().size()==2,"Posting after restart failed");
    click("Profile");
    click("Save profile");
    click("Sign out");
    click("Explore the demo");
    auto list=w.findChild<QListWidget*>();
    require(list && list->count()>=3,"No demo matches");
    auto keyword=w.findChild<QLineEdit*>();
    for(auto field:w.findChildren<QLineEdit*>()) if(field->placeholderText()=="Name, area or number") keyword=field;
    keyword->setText("Nadia");
    require(list->count()==1 && list->item(0)->data(Qt::UserRole).toString()=="Demo 1","Keyword filter failed");
    keyword->clear();
    click("Widen radius");
    click("+");click("−");click("Recenter");click("Center here");
    click("Requests");
    require(w.findChild<QListWidget*>()->count()==8,"Demo requests failed");
    for(auto c:w.findChildren<QComboBox*>()) if(c->findText("Urgent only")>=0) c->setCurrentText("Urgent only");
    require(w.findChild<QListWidget*>()->count()==3,"Urgency filter failed");
    for(auto c:w.findChildren<QComboBox*>()) if(c->findText("My history")>=0) c->setCurrentText("My history");
    require(w.findChild<QListWidget*>()->item(0)->text().startsWith("No matching"),"Empty history failed");
    click("Sign out");
    require(!s.demo,"Demo did not end");
    s.login("01700000003",pw);
    require(s.requests().size()==2 && s.requests(true).size()==2,"History or demo isolation failed");
    QTextStream(stdout) << "LifeLink checks passed" << Qt::endl;
}

int main(int argc,char **argv) {
    QApplication app(argc,argv);
    app.setApplicationName("LifeLink");
    app.setStyle("Fusion");
    app.setPalette(app.style()->standardPalette());
    bool testing = app.arguments().contains("--test");
    try {
        loadAreas();
        Store store;
        if (testing) {
            QTemporaryDir temp;
            require(temp.isValid(),"Cannot create temporary database folder");
            store.open(temp.filePath("test.sqlite"));
            test(store);
            QSqlDatabase::database().close();
            return 0;
        }
        QDir folder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
        require(folder.mkpath("."),"Cannot create the local data folder.");
        store.open(folder.filePath("lifelink.sqlite"));
        Window window(store);
        window.show();
        return app.exec();
    } catch (const QString &message) {
        if (testing) qCritical() << message;
        else QMessageBox::critical(nullptr,"LifeLink",message);
        return 1;
    }
}
