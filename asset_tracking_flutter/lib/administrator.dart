import 'package:flutter/material.dart';

void main() => runApp(MyApp());

class MyApp extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Bottom NavBar Example',
      theme: ThemeData(
        primarySwatch: Colors.blue,
      ),
      home: LoginPage(),
      routes: {
        '/home': (context) => HomePage(),
        '/page1': (context) => Page1(),
        '/page2': (context) => Page2(),
        '/page3': (context) => Page3(),
        '/page4': (context) => Page4(),
        '/page5': (context) => Page5(),
      },
    );
  }
}

class LoginPage extends StatefulWidget {
  @override
  _LoginPageState createState() => _LoginPageState();
}

class _LoginPageState extends State<LoginPage> {
  final _usernameController = TextEditingController();
  final _passwordController = TextEditingController();

  @override
  void dispose() {
    _usernameController.dispose();
    _passwordController.dispose();
    super.dispose();
  }

  void _login() {
    // TODO: Implement login logic
    Navigator.pushNamed(context, '/home');
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('Login'),
      ),
      body: Padding(
        padding: EdgeInsets.all(16.0),
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: <Widget>[
            TextField(
              controller: _usernameController,
              decoration: InputDecoration(
                labelText: 'Username',
              ),
            ),
            TextField(
              controller: _passwordController,
              obscureText: true,
              decoration: InputDecoration(
                labelText: 'Password',
              ),
            ),
            SizedBox(height: 16.0),
            ElevatedButton(
              onPressed: _login,
              child: Text('Login'),
            ),
          ],
        ),
      ),
    );
  }
}

class HomePage extends StatefulWidget {
  @override
  _HomePageState createState() => _HomePageState();
}

class _HomePageState extends State<HomePage> {
  int _currentIndex = 0;

  void _onTabTapped(int index) {
    setState(() {
      _currentIndex = index;
    });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: IndexedStack(
        index: _currentIndex,
        children: <Widget>[
          Page1(), // Page 1
          Page2(), // Page 2
          Page3(), // Page 3
          Page4(), // Page 4
          Page5(), // Page 5
        ],
      ),
      bottomNavigationBar: BottomNavigationBar(
        type: BottomNavigationBarType.fixed,
        currentIndex: _currentIndex,
        onTap: _onTabTapped,
        items: [
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'Profile',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'Assets',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'User Log',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'Events Log',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'Map',
          ),
        ],
      ),
    );
  }
}

// Placeholder pages for demonstration
class Page1 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Profile Page'),
      ),
      body: Center(
        child: Column(
            children: <Widget> [
              Container(
                child:Text('[Profile Image]'),
              ),
              Container(
                child:Text('Name: [Name]'),
              ),
              Container(
                child:Text('[Logout]'),
              )
            ]
          )
      ),
    );
  }
}

class Page2 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - User Log'),
      ),
      body: Center(
        child: Text('[User Log Table]'),
      ),
    );
  }
}

class Page3 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Assets'),
      ),
      body: Center(
        child: Text('[Assets Table]'),
      ),
    );
  }
}

class Page4 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Events Log'),
      ),
      body: Center(
        child: Text('[Events Log Table]')
      ),
    );
  }
}

class Page5 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Map'),
      ),
      body: Center(
        child: SingleChildScrollView(
          scrollDirection: Axis.vertical,
          child: Column(
            children: <Widget> [
              Container(
                child:Image.asset('assets/flr3.jpg'),
              ),
              Container(
                child:Image.asset('assets/flr3.jpg'),
              ),
              Container(
                child:Image.asset('assets/flr3.jpg'),
              )
            ]
          )
        )
      ),
    );
  }
}

