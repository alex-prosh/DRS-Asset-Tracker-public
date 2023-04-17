import 'package:flutter/material.dart';
import 'mainpage.dart';

void main() => runApp(const MyApp());

class MyApp extends StatelessWidget {
    const MyApp({Key? key}) : super(key: key);

    static const String _title = 'Login Screen';

    @override
    Widget build(BuildContext context) {
        return MaterialApp(
            title: _title,
            home: Scaffold(
                appBar: AppBar(title: const Text(_title),backgroundColor: Colors.red),
                body: const MyStatefulWidget(),
            ),
        );
    }
}

class MyStatefulWidget extends StatefulWidget {
    const MyStatefulWidget({Key? key}) : super(key: key);

    @override
    State createState() => _MyStatefulWidgetState();
}

class _MyStatefulWidgetState extends State {
    TextEditingController nameController = TextEditingController();
    TextEditingController passwordController = TextEditingController();

    @override
    Widget build(BuildContext context) {
        return Padding(
            padding: const EdgeInsets.all(10),
            child: ListView(
                children: [
                    Container(
                        alignment: Alignment.center,
                        padding: const EdgeInsets.all(10),
                        child: const Text(
                            'DRS Asset Tracking',
                            style: TextStyle(
                                color: Colors.redAccent,
                                fontWeight: FontWeight.w500,
                                fontSize: 30),
                        )),
                    Container(
                        alignment: Alignment.center,
                        padding: const EdgeInsets.all(10),
                        child: const Text(
                            'Log in',
                            style: TextStyle(fontSize: 20),
                        )),
                    Container(
                        padding: const EdgeInsets.all(10),
                        child: TextField(
                            controller: nameController,
                            decoration: const InputDecoration(
                                border: OutlineInputBorder(),
                                labelText: 'Email',
                            ),
                        ),
                    ),
                    Container(
                        padding: const EdgeInsets.fromLTRB(10, 10, 10, 0),
                        child: TextField(
                            obscureText: true,
                            controller: passwordController,
                            decoration: const InputDecoration(
                                border: OutlineInputBorder(),
                                labelText: 'Password',
                            ),
                        ),
                    ),
                    TextButton(
                        onPressed: () {
                            //forgot password screen
                        },
                        child: const Text('Forgot Password',
                            style: TextStyle(
                                color: Colors.redAccent
                            ),
                        ),
                    ),
                    Container(
                        height: 50,
                        padding: const EdgeInsets.fromLTRB(10, 0, 10, 0),
                        color: Colors.redAccent,
                        child: ElevatedButton(
                            child: const Text(
                                'Login',
                                    style: TextStyle(
                                        color: Colors.white
                                    ),
                            ),

                            onPressed: () {
                                print(nameController.text);
                                print(passwordController.text);
                                Navigator.push(
                                  context,
                                  MaterialPageRoute(builder: (context) => const MainApp())
            );
                            },
                        )
                    ),
                    Row(
                        children: [
                            const Text('Does not have account?'),
                            TextButton(
                                child: const Text(
                                    'Sign in',
                                    style: TextStyle(
                                        fontSize: 20,
                                        color: Colors.redAccent
                                    ),
                                ),
                                onPressed: () {
                                    //signup screen
                                },
                            )
                        ],
                        mainAxisAlignment: MainAxisAlignment.center,
                    ),
                ],
            )
        );
    }
}