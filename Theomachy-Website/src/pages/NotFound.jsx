import { Link } from 'react-router-dom';
import styled from 'styled-components';

const Page = styled.section`
  padding-block: var(--sp-9);
  text-align: center;
  max-width: 40ch;
  margin-inline: auto;
`;

const Code = styled.p`
  font-family: var(--font-mono);
  font-size: var(--text-md);
  color: var(--bronze);
  letter-spacing: 0.2em;
  margin-bottom: var(--sp-5);
`;

const Title = styled.h1`
  font-family: var(--font-display);
  font-size: var(--text-2xl);
  font-weight: 400;
  color: var(--paper);
  margin-bottom: var(--sp-5);
`;

const Text = styled.p`
  color: var(--paper-dim);
  margin-bottom: var(--sp-6);
`;

const BackLink = styled(Link)`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--bronze);
  transition: color var(--dur) var(--ease);

  &:hover {
    color: var(--bronze-bright);
  }
`;

const NotFound = () => (
  <Page>
    <Code>404</Code>
    <Title>No such page.</Title>
    <Text>
      The page you asked for isn’t part of this site — or no longer sits where it
      did.
    </Text>
    <BackLink to="/services">Back to the services →</BackLink>
  </Page>
);

export default NotFound;
