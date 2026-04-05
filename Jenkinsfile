pipeline {
    agent any
    
    parameters {
        string(name: 'REPO_NAME', defaultValue: 'laba4', description: 'Ім’я репозиторію')
        string(name: 'GIT_SSH_URL', defaultValue: 'git@github.com:glunana/laba4.git', description: 'SSH URL до репозиторію')
        string(name: 'BRANCH_NAME', defaultValue: 'main', description: 'Гілка')
    }

    environment {
        CREDENTIALS_ID = 'AGS_Gitea_SSH'
        teacherEmail = 'hlushchenko.a.s.-ia32@edu.kpi.ua' 
    }

    stages {
        stage('Checkout') {
            steps {
                script {
                    def branch = params.BRANCH_NAME.replaceFirst(/^refs\/heads\//, '')
                    git branch: branch, credentialsId: env.CREDENTIALS_ID, url: params.GIT_SSH_URL
                }
            }
        }

        stage('Build') {
            steps {
                script {
                    sh 'gcc -o main main.c'
                    if (!fileExists('./main')) {
                        error "main не знайдено. Етап Build міг пройти невдало."
                    }
                }
            }
        }

        stage('Define Variant') {
            steps {
                script {
                    def output = sh(script: "echo dummy | ./main", returnStdout: true).trim()
                    def outputLines = output.split('\n')
                    def variantLine = outputLines[0].trim()
                    def variant = variantLine as Integer
                    echo "Визначено варіант: ${variant}"

                    if (variant == 1) {
                        testCases = [
                            ['input': 'hello', 'expected': 'HeLlO'],
                            ['input': '123456', 'expected': '123456'],
                            ['input': 'Hello world 123', 'expected': 'HeLlO WoRlD 123']
                        ]
                    } else {
                        error "Unsupported variant: ${variant}"
                    }
                }
            }
        }

        stage('Test') {
            steps {
                script {
                    reportContent = new StringBuilder("<html><body><h1>Test report</h1><table border='1'>")
                    reportContent.append("<tr><th>Input</th><th>Expected</th><th>Output</th><th>Status</th></tr>")

                    testCases.each { testCase ->
                        def testOutput = sh(script: "echo ${testCase.input} | ./main", returnStdout: true).trim().split('\n')
                        def result = testOutput[1].trim()
                        def passed = (result == testCase.expected)
                        
                        reportContent.append("<tr><td>${testCase.input}</td><td>${testCase.expected}</td><td>${result}</td><td>${passed ? 'Passed' : 'Failed'}</td></tr>")
                        
                        if (!passed) {
                            reportContent.append("</table></body></html>")
                            writeFile file: 'report.html', text: reportContent.toString()
                            error "Test failed: expected '${testCase.expected}', but got '${result}'"
                        }
                    }
                    reportContent.append("</table></body></html>")
                    writeFile file: 'report.html', text: reportContent.toString()
                }
            }
        }
    }

    post {
        always {
            publishHTML([
                allowMissing: false,
                alwaysLinkToLastBuild: true,
                keepAll: true,
                reportDir: '.',
                reportFiles: 'report.html',
                reportName: 'Test Report'
            ])
        }
    }
}
